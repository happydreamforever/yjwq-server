#include "mysteriousshopinmallconfig.hpp"
#include "world.h"
#include "servercommon/configcommon.h"
#include "servercommon/string/gameworldstr.h"
#include "servercommon/mysteriousshopinmalldef.hpp"
#include "obj/character/role.h"

MysteriousShopInMallConfig::MysteriousShopInMallConfig()
{

}

MysteriousShopInMallConfig::~MysteriousShopInMallConfig()
{

}

bool MysteriousShopInMallConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"Load MysteriousshopinMall config [%s] Error.%s", configname.c_str(),document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		sprintf(errinfo,"Load MysteriousshopinMall config [%s] Error.cannot find root node.", configname.c_str());
		*err = errinfo;
		return false;
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("other");
		if (NULL == root_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		int ret = this->InitOtherConfig(root_element);
		if (ret)
		{
			sprintf(errinfo,"%s: InitOtherConfig failed %d", configname.c_str(), ret);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("mysterious_shop_item");
		if (NULL == root_element)
		{
			*err = configname + ": no [mysterious_shop_item].";
			return false;
		}

		int ret = this->InitMysteriousShopItemConfig(root_element);
		if (ret)
		{
			sprintf(errinfo,"%s: InitMysteriousShopItemConfig failed %d", configname.c_str(), ret);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

const MysteriousShopItem * MysteriousShopInMallConfig::GetMysteriousShopItemCfg(int seq)
{
	if (seq < 0 || seq >= static_cast<int>(m_mysterious_shop_item_cfg.mysterious_shop_item_vec.size()))
	{
		return NULL;
	}

	return &m_mysterious_shop_item_cfg.mysterious_shop_item_vec[seq];
}

void MysteriousShopInMallConfig::GetRandSeqList(Role *role, int seq_list[], int count)
{
	if (NULL == role)
	{
		return;
	}

	if (m_mysterious_shop_item_cfg.mysterious_shop_item_vec.empty())
	{
		return;
	}

	std::vector<MysteriousShopItem>::iterator refresh_begin_iter;
	std::vector<MysteriousShopItem>::iterator iter = m_mysterious_shop_item_cfg.mysterious_shop_item_vec.begin();

	//找出起始位置
	for (; iter != m_mysterious_shop_item_cfg.mysterious_shop_item_vec.end(); ++iter)
	{
		if (role->GetLevel() < iter->level)
		{
			continue;
		}

		refresh_begin_iter = iter;
		break;
	}

	//计算总权重
	int weight = 0;
	for (; iter != m_mysterious_shop_item_cfg.mysterious_shop_item_vec.end(); ++iter)
	{
		weight += iter->refresh_weight;
	}

	if (weight <= 0)
	{
		return;
	}

	//开始刷新
	for (int i = 0; i < count; i++)
	{
		int rand_weight = rand() % weight;
		for (iter = refresh_begin_iter; iter != m_mysterious_shop_item_cfg.mysterious_shop_item_vec.end(); iter++)
		{
			if (rand_weight < iter->refresh_weight)
			{
				seq_list[i] = iter->seq;
				if (iter->is_broadcast && iter->can_broadcast)
				{
					int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_mysteriousshop_refresh_good_item,
						role->GetUID(), role->GetName(), role->GetCamp(), iter->item.item_id);
					if (length > 0)
					{
						World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
					}

					iter->can_broadcast = false;
				}

				break;
			}
			else
			{
				rand_weight -= iter->refresh_weight;
			}
		}
	}

	for (iter = refresh_begin_iter; iter != m_mysterious_shop_item_cfg.mysterious_shop_item_vec.end(); iter++)
	{
		iter->can_broadcast = true;
	}
}

int MysteriousShopInMallConfig::InitOtherConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "item_count", m_other_cfg.item_count) || m_other_cfg.item_count <= 0 || m_other_cfg.item_count >= MYSTERIOUSSHOP_ITEM_MAX_COUNT)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "consume_diamond", m_other_cfg.consume_diamond) || m_other_cfg.consume_diamond < 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement, "first_refresh_time", m_other_cfg.refresh_time[0]) || m_other_cfg.refresh_time[0] <= 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElement, "second_refresh_time", m_other_cfg.refresh_time[1]) || m_other_cfg.refresh_time[1] <= 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(dataElement, "third_refresh_time", m_other_cfg.refresh_time[2]) || m_other_cfg.refresh_time[2] <= 0)
	{
		return -6;
	}

	if (!GetSubNodeValue(dataElement, "fourth_refresh_time", m_other_cfg.refresh_time[3]) || m_other_cfg.refresh_time[3] <= 0)
	{
		return -7;
	}

	if (!GetSubNodeValue(dataElement, "fifth_refresh_time", m_other_cfg.refresh_time[4]) || m_other_cfg.refresh_time[4] <= 0)
	{
		return -8;
	}

	return 0;
}

int MysteriousShopInMallConfig::InitMysteriousShopItemConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1;
	}

	while (NULL != dataElement)
	{
		MysteriousShopItem shop_item;
		if (!GetSubNodeValue(dataElement, "seq", shop_item.seq) || shop_item.seq < 0)
		{
			return -2;
		}

		TiXmlElement *item_element = dataElement->FirstChildElement("item");
		if (NULL != item_element)
		{
			if (!shop_item.item.ReadConfig(item_element))
			{
				return -3;
			}
		}

		if (!GetSubNodeValue(dataElement, "price", shop_item.price) || shop_item.price < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "price", shop_item.buy_limit) || shop_item.buy_limit <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "refresh_weight", shop_item.refresh_weight) || shop_item.refresh_weight < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "is_broadcast", shop_item.is_broadcast))
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "dicount", shop_item.dicount) || shop_item.dicount < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "level", shop_item.level) || shop_item.level < 0)
		{
			return -9;
		}

		if (!m_mysterious_shop_item_cfg.mysterious_shop_item_vec.empty())
		{
			if (shop_item.level > m_mysterious_shop_item_cfg.mysterious_shop_item_vec.back().level)
			{
				return -10;
			}
		}

		m_mysterious_shop_item_cfg.mysterious_shop_item_vec.push_back(shop_item);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}