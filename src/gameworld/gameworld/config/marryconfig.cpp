#include "marryconfig.hpp"
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "item/itempool.h"
#include "item/itemgriddata.h"
#include "item/itembase.h"
#include "equipment/equipment.h"
#include "checkresourcecenter.hpp"

MarryConfig::MarryConfig() 
	: m_marry_xunyou_hongbao_item_id(0), m_marry_xunyou_flower_item_id(0), m_marry_reserve_item_id(0), m_point_count(0), m_marry_scene_id(0), m_bai_tiandi_pos(0, 0), m_marry_need_intimacy(0), 
	m_marry_xunyou_hongbao_drop_num(0), m_marry_xunyou_hongbao_drop_dis(0), m_marry_xunyou_add_exp_interval(0), m_marry_xunyou_marryobj_speed(0), m_marry_xunyou_marryobj_count(0)
{
	memset(m_marry_xunyou_opera_count_list, 0, sizeof(m_marry_xunyou_opera_count_list));
}

MarryConfig::~MarryConfig()
{

}

bool MarryConfig::Init(const std::string &path, std::string *err)
{
	TiXmlDocument document;

	if (path == "" || !document.LoadFile(path))
	{
		*err = path + ": Load Marry Config Error,\n " + document.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (!RootElement)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	{
		TiXmlElement *MarryLevelCfgListElement = RootElement->FirstChildElement("marry_level_cfg_list");
		if (NULL == MarryLevelCfgListElement)
		{
			*err = path + ": xml node error in [marry_level_cfg_list]";
			return false;
		}

		TiXmlElement *MarryLevelElement = MarryLevelCfgListElement->FirstChildElement("marry_level_cfg");
		if (NULL == MarryLevelElement)
		{
			*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg]";
			return false;
		}

		while (NULL != MarryLevelElement)
		{
			int marry_level = 0;
			if (!GetSubNodeValue(MarryLevelElement, "marry_level", marry_level) || marry_level < MARRY_LEVEL_TYPE_INVALID || marry_level > MARRY_LEVEL_TYPE_MAX)
			{
				*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->marry_level]";
				return false;
			}

			if (!m_marry_level_cfg_list[marry_level].Invalid())
			{
				*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->marry_level] repeat";
				return false;
			}

			if (!GetSubNodeValue(MarryLevelElement, "need_intimacy", m_marry_level_cfg_list[marry_level].need_intimacy) || m_marry_level_cfg_list[marry_level].need_intimacy <= 0)
			{
				*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->need_intimacy]";
				return false;
			}

			if (!GetSubNodeValue(MarryLevelElement, "need_coin", m_marry_level_cfg_list[marry_level].need_coin) || m_marry_level_cfg_list[marry_level].need_coin < 0)
			{
				*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->need_coin]";
				return false;
			}

			if (!GetSubNodeValue(MarryLevelElement, "need_gold", m_marry_level_cfg_list[marry_level].need_gold) || m_marry_level_cfg_list[marry_level].need_gold < 0)
			{
				*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->need_gold]";
				return false;
			}

			TiXmlElement *RewardShizhuangListElement = MarryLevelElement->FirstChildElement("reward_shizhuang_list");
			if (NULL == RewardShizhuangListElement)
			{
				*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->reward_shizhuang_list]";
				return false;
			}

			TiXmlElement *RewardShizhuangElement = RewardShizhuangListElement->FirstChildElement("reward_shizhuang");
			if (NULL == RewardShizhuangElement)
			{
				*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->reward_shizhuang_list->reward_shizhuang]";
				return false;
			}

			int shizhuang_count = 0;
			while (NULL != RewardShizhuangElement)
			{
				if (shizhuang_count >= MARRY_LEVEL_REWARD_SHIZHUANG_NUM)
				{
					*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->reward_shizhuang_list->reward_shizhuang] more than limit";
					return false;
				}

				MarryLevelShizhuangCfg *shizhuang_cfg = &m_marry_level_cfg_list[marry_level].reward_shizhuang_list[shizhuang_count];

				if (!GetSubNodeValue(RewardShizhuangElement, "prof", shizhuang_cfg->prof) || shizhuang_cfg->prof < PROF_TYPE_INVALID || shizhuang_cfg->prof >= PROF_TYPE_MAX)
				{
					*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->reward_shizhuang_list->reward_shizhuang->prof]";
					return false;
				}

				if (!GetSubNodeValue(RewardShizhuangElement, "sex", shizhuang_cfg->sex) || shizhuang_cfg->sex < FEMALE || shizhuang_cfg->sex > MALE)
				{
					*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->reward_shizhuang_list->reward_shizhuang->sex]";
					return false;
				}

				if (!GetSubNodeValue(RewardShizhuangElement, "item_id", shizhuang_cfg->shizhuang_item.item_id) || NULL == ITEMPOOL->GetItem(shizhuang_cfg->shizhuang_item.item_id))
				{
					*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->reward_shizhuang_list->reward_shizhuang->item_id]";
					return false;
				}

				if (!GetSubNodeValue(RewardShizhuangElement, "item_num", shizhuang_cfg->shizhuang_item.num) || shizhuang_cfg->shizhuang_item.num <= 0)
				{
					*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->reward_shizhuang_list->reward_shizhuang->num]";
					return false;
				}
				if (!ItemBase::CanMerge(shizhuang_cfg->shizhuang_item.item_id) && shizhuang_cfg->shizhuang_item.num > 1)
				{
					*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->reward_shizhuang_list->reward_shizhuang->num]";
					return false;
				}

				if (!GetSubNodeValue(RewardShizhuangElement, "is_bind", shizhuang_cfg->shizhuang_item.is_bind))
				{
					*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->reward_shizhuang_list->reward_shizhuang->is_bind]";
					return false;
				}

				++ shizhuang_count;
				RewardShizhuangElement = RewardShizhuangElement->NextSiblingElement();
			}
			m_marry_level_cfg_list[marry_level].reward_shizhuang_count = shizhuang_count;

			TiXmlElement *RewardItemElement = MarryLevelElement->FirstChildElement("reward_item");
			if (NULL == RewardItemElement)
			{
				*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->reward_item]";
				return false;
			}

			int reward_item_count = 0;
			while(NULL != RewardItemElement)
			{
				if (reward_item_count >= MARRY_REWARD_ITEM_MAX_NUM)
				{
					*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->reward_item]";
					return false;
				}

				ItemConfigData *item = &m_marry_level_cfg_list[marry_level].reward_item_list[reward_item_count];
				if (!GetSubNodeValue(RewardItemElement, "item_id", item->item_id) || NULL == ITEMPOOL->GetItem(item->item_id))
				{
					*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->reward_item->item_id]";
					return false;
				}

				if (!GetSubNodeValue(RewardItemElement, "item_num", item->num) || item->num <= 0)
				{
					*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->reward_item->item_num]";
					return false;
				}
				if (!ItemBase::CanMerge(item->item_id) && item->num > 1)
				{
					*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->reward_item->item_num]";
					return false;
				}

				if (!GetSubNodeValue(RewardItemElement, "is_bind", item->is_bind))
				{
					*err = path + ": xml node error in [marry_level_cfg_list->marry_level_cfg->reward_item->is_bind]";
					return false;
				}

				++ reward_item_count;
				RewardItemElement = RewardItemElement->NextSiblingElement();
			}
			m_marry_level_cfg_list[marry_level].reward_count = reward_item_count;

			MarryLevelElement = MarryLevelElement->NextSiblingElement();
		}
	}

	{
		TiXmlElement *MarryXunYouElement = RootElement->FirstChildElement("marry_xunyou");
		if (NULL == MarryXunYouElement)
		{
			*err = path + ": xml node error in [marry_xunyou]";
			return false;
		}

		if (!GetSubNodeValue(MarryXunYouElement, "sa_hongbao_count", m_marry_xunyou_opera_count_list[MARRY_XUNYOU_OPERA_TYPE_SA_HONGBAO]) || m_marry_xunyou_opera_count_list[MARRY_XUNYOU_OPERA_TYPE_SA_HONGBAO] <= 0)
		{
			*err = path + ": xml node error in [marry_xunyou->sa_hongbao_count]";
			return false;
		}

		if (!GetSubNodeValue(MarryXunYouElement, "ranfang_yanhua_count", m_marry_xunyou_opera_count_list[MARRY_XUNYOU_OPERA_TYPE_RANFANG_YANHUA]) || m_marry_xunyou_opera_count_list[MARRY_XUNYOU_OPERA_TYPE_RANFANG_YANHUA] <= 0)
		{
			*err = path + ": xml node error in [marry_xunyou->ranfang_yanhua_count]";
			return false;
		}

		if (!GetSubNodeValue(MarryXunYouElement, "meigui_biaobai_count", m_marry_xunyou_opera_count_list[MARRY_XUNYOU_OPERA_TYPE_MEIGUI_BIAOBAI]) || m_marry_xunyou_opera_count_list[MARRY_XUNYOU_OPERA_TYPE_MEIGUI_BIAOBAI] <= 0)
		{
			*err = path + ": xml node error in [marry_xunyou->ranfang_yanhua_count]";
			return false;
		}

		if (!GetSubNodeValue(MarryXunYouElement, "hongbao_item_id", m_marry_xunyou_hongbao_item_id) || NULL == ITEMPOOL->GetItem(m_marry_xunyou_hongbao_item_id))
		{
			*err = path + ": xml node error in [marry_xunyou->hongbao_item_id]";
			return false;
		}

		if (!GetSubNodeValue(MarryXunYouElement, "flower_item_id", m_marry_xunyou_flower_item_id) || NULL == ITEMPOOL->GetItem(m_marry_xunyou_flower_item_id))
		{
			*err = path + ": xml node error in [marry_xunyou->flower_item_id]";
			return false;
		}

		TiXmlElement *XunYouPointListElement = MarryXunYouElement->FirstChildElement("xunyou_point_list");
		if (NULL == XunYouPointListElement)
		{
			*err = path + ": xml node error in [marry_xunyou->xunyou_point_list]";
			return false;
		}

		TiXmlElement *DesPointElement = XunYouPointListElement->FirstChildElement("des_point");
		if (NULL == DesPointElement)
		{
			*err = path + ": xml node error in [marry_xunyou->xunyou_point_list->des_point]";
			return false;
		}

		int point_count = 0;
		while (NULL != DesPointElement)
		{
			if (point_count >= MARRY_XUNYOU_POINT_MAX_NUM)
			{
				*err = path + ": xml node error in [marry_xunyou->xunyou_point_list->des_point] more than limit";
				return false;
			}

			MarryXunYouPoint *point = &m_marry_xunyou_point_list[point_count];

			if (!GetSubNodeValue(DesPointElement, "pos_x", point->pos.x) || point->pos.x <= 0)
			{
				*err = path + ": xml node error in [marry_xunyou->xunyou_point_list->des_point->pos_x]";
				return false;
			}

			if (!GetSubNodeValue(DesPointElement, "pos_y", point->pos.y) || point->pos.y <= 0)
			{
				*err = path + ": xml node error in [marry_xunyou->xunyou_point_list->des_point->pos_y]";
				return false;
			}

			if (!GetSubNodeValue(DesPointElement, "stop_time", point->stop_time) || point->stop_time < 0)
			{
				*err = path + ": xml node error in [marry_xunyou->xunyou_point_list->des_point->stop_time]";
				return false;
			}

			++ point_count;
			DesPointElement = DesPointElement->NextSiblingElement();
		}
		m_point_count = point_count;
	}

	{
		TiXmlElement *MarryHunYanlement = RootElement->FirstChildElement("marry_hunyan");
		if (NULL == MarryHunYanlement)
		{
			*err = path + ": xml node error in [marry_hunyan]";
			return false;
		}

		if (!GetSubNodeValue(MarryHunYanlement, "hunyan_scene_id", m_marry_hunyan_cfg.scene_id) || m_marry_hunyan_cfg.scene_id <= 0)
		{
			*err = path + ": xml node error in [marry_hunyan->hunyan_scene_id]";
			return false;
		}
		//CheckResourceCenter::Instance().GetSceneCheck()->Add(m_marry_hunyan_cfg.scene_id);

		if (!GetSubNodeValue(MarryHunYanlement, "enter_pos_x", m_marry_hunyan_cfg.enter_pos.x) || m_marry_hunyan_cfg.enter_pos.x <= 0)
		{
			*err = path + ": xml node error in [marry_hunyan->enter_pos_x]";
			return false;
		}

		if (!GetSubNodeValue(MarryHunYanlement, "enter_pos_y", m_marry_hunyan_cfg.enter_pos.y) || m_marry_hunyan_cfg.enter_pos.y <= 0)
		{
			*err = path + ": xml node error in [marry_hunyan->enter_pos_y]";
			return false;
		}

		if (!GetSubNodeValue(MarryHunYanlement, "add_exp", m_marry_hunyan_cfg.add_exp) || m_marry_hunyan_cfg.add_exp <= 0)
		{
			*err = path + ": xml node error in [marry_hunyan->add_exp]";
			return false;
		}

		if (!GetSubNodeValue(MarryHunYanlement, "invite_rune_item_id", m_marry_hunyan_cfg.invite_rune_item_id) || NULL == ITEMPOOL->GetItem(m_marry_hunyan_cfg.invite_rune_item_id))
		{
			*err = path + ": xml node error in [marry_hunyan->invite_rune_item_id]";
			return false;
		}

		if (!GetSubNodeValue(MarryHunYanlement, "firework_item_id", m_marry_hunyan_cfg.firework_item_id) || NULL == ITEMPOOL->GetItem(m_marry_hunyan_cfg.firework_item_id))
		{
			*err = path + ": xml node error in [marry_hunyan->firework_item_id]";
			return false;
		}

		if (!GetSubNodeValue(MarryHunYanlement, "firework_add_exp", m_marry_hunyan_cfg.firework_add_exp) || m_marry_hunyan_cfg.firework_add_exp <= 0)
		{
			*err = path + ": xml node error in [marry_hunyan->firework_add_exp]";
			return false;
		}

		TiXmlElement *HunYanBlessGiftListlement = MarryHunYanlement->FirstChildElement("bless_gift_list");
		if (NULL == HunYanBlessGiftListlement)
		{
			*err = path + ": xml node error in [marry_hunyan->bless_gift_list]";
			return false;
		}

		TiXmlElement *HunYanBlessGiftlement = HunYanBlessGiftListlement->FirstChildElement("bless_gift");
		if (NULL == HunYanBlessGiftlement)
		{
			*err = path + ": xml node error in [marry_hunyan->bless_gift_list->bless_gift]";
			return false;
		}

		int bless_gift_count = 0;
		while (NULL != HunYanBlessGiftlement)
		{
			if (bless_gift_count >= MARRY_HUNYAN_BLESS_GIFT_MAX_NUM)
			{
				*err = path + ": xml node error in [marry_hunyan->bless_gift_list->bless_gift] more than limit";
				return false;
			}

			MarryHunyanBlessGift *gift = &m_marry_hunyan_cfg.bless_gift_list[bless_gift_count];

			if (!GetSubNodeValue(HunYanBlessGiftlement, "gift_coin", gift->gift_coin) || gift->gift_coin < 0)
			{
				*err = path + ": xml node error in [marry_hunyan->bless_gift_list->bless_gift->gift_coin]";
				return false;
			}

			if (!GetSubNodeValue(HunYanBlessGiftlement, "item_cost_gold", gift->item_cost_gold) || gift->item_cost_gold < 0)
			{
				*err = path + ": xml node error in [marry_hunyan->bless_gift_list->bless_gift->item_cost_gold]";
				return false;
			}

			if (!GetSubNodeValue(HunYanBlessGiftlement, "item_id", gift->gift_item.item_id) || (gift->gift_item.item_id > 0 && NULL == ITEMPOOL->GetItem(gift->gift_item.item_id)))
			{
				*err = path + ": xml node error in [marry_hunyan->bless_gift_list->bless_gift->item_id]";
				return false;
			}

			if (!GetSubNodeValue(HunYanBlessGiftlement, "item_num", gift->gift_item.num) || gift->gift_item.num < 0)
			{
				*err = path + ": xml node error in [marry_hunyan->bless_gift_list->bless_gift->item_num]";
				return false;
			}
			if (!ItemBase::CanMerge(gift->gift_item.item_id) && gift->gift_item.num > 1)
			{
				*err = path + ": xml node error in [marry_hunyan->bless_gift_list->bless_gift->item_num]";
				return false;
			}

			if (!GetSubNodeValue(HunYanBlessGiftlement, "item_is_bind", gift->gift_item.is_bind))
			{
				*err = path + ": xml node error in [marry_hunyan->bless_gift_list->bless_gift->item_is_bind]";
				return false;
			}

			++ bless_gift_count;
			HunYanBlessGiftlement = HunYanBlessGiftlement->NextSiblingElement();
		}
		m_marry_hunyan_cfg.bless_gift_count = bless_gift_count;
	}

	{
		if (!GetSubNodeValue(RootElement, "marry_scene_id", m_marry_scene_id) || m_marry_scene_id <= 0)
		{
			*err = path + ": xml node error in [marry_scene_id]";
			return false;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(m_marry_scene_id);

		if (!GetSubNodeValue(RootElement, "marry_bai_tiandi_pos_x", m_bai_tiandi_pos.x) || m_bai_tiandi_pos.x <= 0)
		{
			*err = path + ": xml node error in [marry_bai_tiandi_pos_x]";
			return false;
		}

		if (!GetSubNodeValue(RootElement, "marry_bai_tiandi_pos_y", m_bai_tiandi_pos.y) || m_bai_tiandi_pos.y <= 0)
		{
			*err = path + ": xml node error in [marry_bai_tiandi_pos_y]";
			return false;
		}

		if (!GetSubNodeValue(RootElement, "marry_need_intimacy", m_marry_need_intimacy) || m_marry_need_intimacy <= 0)
		{
			*err = path + ": xml node error in [marry_need_intimacy]";
			return false;
		}

		if (!GetSubNodeValue(RootElement, "marry_xunyou_hongbao_drop_num", m_marry_xunyou_hongbao_drop_num) || m_marry_xunyou_hongbao_drop_num <= 0)
		{
			*err = path + ": xml node error in [marry_xunyou_hongbao_drop_num]";
			return false;
		}

		if (!GetSubNodeValue(RootElement, "marry_xunyou_hongbao_drop_dis", m_marry_xunyou_hongbao_drop_dis) || m_marry_xunyou_hongbao_drop_dis <= 0)
		{
			*err = path + ": xml node error in [marry_xunyou_hongbao_drop_dis]";
			return false;
		}

		if (!GetSubNodeValue(RootElement, "marry_xunyou_add_exp_interval", m_marry_xunyou_add_exp_interval) || m_marry_xunyou_add_exp_interval <= 0)
		{
			*err = path + ": xml node error in [marry_xunyou_add_exp_interval]";
			return false;
		}

		if (!GetSubNodeValue(RootElement, "marry_xunyou_marryobj_speed", m_marry_xunyou_marryobj_speed) || m_marry_xunyou_marryobj_speed <= 0)
		{
			*err = path + ": xml node error in [marry_xunyou_marryobj_speed]";
			return false;
		}

		if (!GetSubNodeValue(RootElement, "marry_reserve_item_id", m_marry_reserve_item_id) || NULL == ITEMPOOL->GetItem(m_marry_reserve_item_id))
		{
			*err = path + ": xml node error in [marry_reserve_item_id]";
			return false;
		}

		TiXmlElement *MarryMarryobjDisListlement = RootElement->FirstChildElement("marry_xunyou_marryobj_dis_list");
		if (NULL == MarryMarryobjDisListlement)
		{
			*err = path + ": xml node error in [marry_xunyou_marryobj_dis_list]";
			return false;
		}

		TiXmlElement *MarryMarryobjDislement = MarryMarryobjDisListlement->FirstChildElement("dis");
		if (NULL == MarryMarryobjDislement)
		{
			*err = path + ": xml node error in [marry_xunyou_marryobj_dis_list->dis]";
			return false;
		}

		int marryobj_count = 0;
		while (NULL != MarryMarryobjDislement)
		{
			if (marryobj_count >= MARRY_MARRYOBJ_MAX_NUM)
			{
				*err = path + ": xml node error in [marry_xunyou_marryobj_dis_list->dis] more than limit";
				return false;
			}

			if (!GetNodeValue(MarryMarryobjDislement, m_marry_xunyou_marryobj_dis_list[marryobj_count]) || m_marry_xunyou_marryobj_dis_list[marryobj_count] < 0)
			{
				*err = path + ": xml node error in [marry_xunyou_marryobj_dis_list->dis]";
				return false;
			}

			++ marryobj_count;
			MarryMarryobjDislement = MarryMarryobjDislement->NextSiblingElement();
		}
		m_marry_xunyou_marryobj_count = marryobj_count;
	}

	{
		// ¹ºÂòÑ²ÓÎ²Ù×÷ÅäÖÃ
		TiXmlElement *buyXunyouOperaElement = RootElement->FirstChildElement("buy_xunyou_opera_cfg");
		if (NULL == buyXunyouOperaElement)
		{
			*err = path + ": xml node error in [buy_xunyou_opera_cfg]";
			return false;
		}

		int need_gold = 0;
		int buy_times = 0;

		if (!GetSubNodeValue(buyXunyouOperaElement, "hongbao_need_gold", need_gold) || need_gold <= 0)
		{
			*err = path + ": xml node error in [buy_xunyou_opera_cfg->hongbao_need_gold]";
			return false;
		}

		if (!GetSubNodeValue(buyXunyouOperaElement, "hongbao_buy_times", buy_times) || buy_times <= 0)
		{
			*err = path + ": xml node error in [buy_xunyou_opera_cfg->buy_times]";
			return false;
		}

		m_buy_xunyou_cfg_list[MARRY_XUNYOU_OPERA_TYPE_SA_HONGBAO].need_gold = need_gold;
		m_buy_xunyou_cfg_list[MARRY_XUNYOU_OPERA_TYPE_SA_HONGBAO].buy_times = buy_times;

		if (!GetSubNodeValue(buyXunyouOperaElement, "yanhua_need_gold", need_gold) || need_gold <= 0)
		{
			*err = path + ": xml node error in [buy_xunyou_opera_cfg->yanhua_need_gold]";
			return false;
		}

		if (!GetSubNodeValue(buyXunyouOperaElement, "yanhua_buy_times", buy_times) || buy_times <= 0)
		{
			*err = path + ": xml node error in [buy_xunyou_opera_cfg->yanhua_buy_times]";
			return false;
		}

		m_buy_xunyou_cfg_list[MARRY_XUNYOU_OPERA_TYPE_RANFANG_YANHUA].need_gold = need_gold;
		m_buy_xunyou_cfg_list[MARRY_XUNYOU_OPERA_TYPE_RANFANG_YANHUA].buy_times = buy_times;

		if (!GetSubNodeValue(buyXunyouOperaElement, "meigui_need_gold", need_gold) || need_gold <= 0)
		{
			*err = path + ": xml node error in [buy_xunyou_opera_cfg->meigui_need_gold]";
			return false;
		}

		if (!GetSubNodeValue(buyXunyouOperaElement, "meigui_buy_times", buy_times) || buy_times <= 0)
		{
			*err = path + ": xml node error in [buy_xunyou_opera_cfg->meigui_buy_times]";
			return false;
		}

		m_buy_xunyou_cfg_list[MARRY_XUNYOU_OPERA_TYPE_MEIGUI_BIAOBAI].need_gold = need_gold;
		m_buy_xunyou_cfg_list[MARRY_XUNYOU_OPERA_TYPE_MEIGUI_BIAOBAI].buy_times = buy_times;
	}

	return true;
}

bool MarryConfig::GetMarryLevelCost(int marry_level, int *need_intimacy, int *need_coin, int *need_gold)
{
	if (marry_level <= MARRY_LEVEL_TYPE_INVALID || marry_level >= MARRY_LEVEL_TYPE_MAX) return false;

	if (NULL != need_intimacy) *need_intimacy = m_marry_level_cfg_list[marry_level].need_intimacy;
	if (NULL != need_coin) *need_coin = m_marry_level_cfg_list[marry_level].need_coin;
	if (NULL != need_gold) *need_gold = m_marry_level_cfg_list[marry_level].need_gold;

	return true;
}

int MarryConfig::GetMarryXunyouOperaCount(int opera_type)
{
	if (opera_type <= MARRY_XUNYOU_OPERA_TYPE_INVALID || opera_type >= MARRY_XUNYOU_OPERA_TYPE_MAX) return 0;

	return m_marry_xunyou_opera_count_list[opera_type];
}

int MarryConfig::GetMarryXunyouPointStopTimeS(int point_index)
{
	if (point_index < 0 || point_index >= m_point_count) return 0;

	return m_marry_xunyou_point_list[point_index].stop_time;
}

const Posi MarryConfig::GetMarryXunyouPointPos(int point_index)
{
	if (point_index < 0 || point_index >= m_point_count) return Posi(0, 0);

	return m_marry_xunyou_point_list[point_index].pos;
}

bool MarryConfig::GetMarryHunyanEnterPos(int *scene_id, Posi *pos)
{
	if (NULL == scene_id || NULL == pos) return false;

	*scene_id = m_marry_hunyan_cfg.scene_id;
	*pos = m_marry_hunyan_cfg.enter_pos;

	return true;
}

MarryHunyanBlessGift * MarryConfig::GetMarryHunyanBlessGift(int index)
{
	if (index < 0 || index >= m_marry_hunyan_cfg.bless_gift_count) return NULL;

	return &m_marry_hunyan_cfg.bless_gift_list[index];
}

int MarryConfig::GetMarryLevelReward(int marry_level, char prof, char sex, ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM])
{
	UNSTD_STATIC_CHECK(MARRY_REWARD_ITEM_MAX_NUM <= MAX_ATTACHMENT_ITEM_NUM);

	if (marry_level <= MARRY_LEVEL_TYPE_INVALID || marry_level >= MARRY_LEVEL_TYPE_MAX 
		|| prof <= PROF_TYPE_INVALID || prof >= PROF_TYPE_MAX || sex < FEMALE || sex > MALE) return 0;

	if (prof > PROF_TYPE_PROF_ZHUANZHI_BASE) prof -= PROF_TYPE_PROF_ZHUANZHI_BASE;

	int reward_count = m_marry_level_cfg_list[marry_level].reward_count;

	for (int i = 0; i < reward_count; i++)
	{
		reward_item_list[i] = m_marry_level_cfg_list[marry_level].reward_item_list[i];
	}

	if (reward_count < MAX_ATTACHMENT_ITEM_NUM)
	{
		for (int i = 0; i < m_marry_level_cfg_list[marry_level].reward_shizhuang_count; i++)
		{
			MarryLevelShizhuangCfg *shizhuang = &m_marry_level_cfg_list[marry_level].reward_shizhuang_list[i];
			if (shizhuang->prof == prof && shizhuang->sex == sex)
			{
				reward_item_list[reward_count] = shizhuang->shizhuang_item;
				++ reward_count;
				break;
			}
		}
	}

	return reward_count;
}

ItemID MarryConfig::GetMarryLevelHunJieItemID(int marry_level)
{
	if (marry_level <= MARRY_LEVEL_TYPE_INVALID || marry_level >= MARRY_LEVEL_TYPE_MAX) return 0;

	for (int i = 0; i < m_marry_level_cfg_list[marry_level].reward_count; i++)
	{
		ItemConfigData &item_data = m_marry_level_cfg_list[marry_level].reward_item_list[i];

		const ItemBase *item_base = ITEMPOOL->GetItem(item_data.item_id);
		if (NULL == item_base) continue;
		
		if (ItemBase::I_TYPE_EQUIPMENT == item_base->GetItemType())
		{
			const Equipment *equipment = (const Equipment*)item_base;

			{
				return equipment->GetItemId();
			}
		}
	}

	return 0;
}

int MarryConfig::GetMarryXunyouMarryobjDis(int marryobj_seq)
{
	if (marryobj_seq < 0 || marryobj_seq >= m_marry_xunyou_marryobj_count) return 0;

	return m_marry_xunyou_marryobj_dis_list[marryobj_seq];
}

bool MarryConfig::GetBuyXunyouOperaCfg(int op_type, int *need_gold, int *buy_times)
{
	if (op_type <= MARRY_XUNYOU_OPERA_TYPE_INVALID || op_type >= MARRY_XUNYOU_OPERA_TYPE_MAX || 
		NULL == need_gold || NULL == buy_times)
	{
		return false;
	}

	*need_gold = m_buy_xunyou_cfg_list[op_type].need_gold;
	*buy_times = m_buy_xunyou_cfg_list[op_type].buy_times;

	return true;
}
