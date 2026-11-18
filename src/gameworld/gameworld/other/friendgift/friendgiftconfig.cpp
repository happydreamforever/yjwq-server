#include "friendgiftconfig.hpp"
#include "obj/character/attribute.hpp"
#include "item/itempool.h"
#include "servercommon/configcommon.h"
#include "servercommon/struct/friendgiftparam.hpp"

FriendGiftConfig::FriendGiftConfig()
{

}

FriendGiftConfig::~FriendGiftConfig()
{

}

bool FriendGiftConfig::Init(const std::string &path, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (path == "" || !document.LoadFile(path))
	{
		sprintf(errinfo,"%s: Load FootPrint Error,\n %s.", path.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	{
		TiXmlElement *elem = RootElement->FirstChildElement("other");
		if (NULL == elem)
		{
			sprintf(errinfo,"%s:xml node error in node [config->other]", path.c_str());
			*err =  errinfo;
			return false;
		}

		iRet = this->InitOther(elem);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s InitOther fail %d ", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *elem = RootElement->FirstChildElement("friend_heli_cond");
		if (NULL == elem)
		{
			sprintf(errinfo,"%s:xml node error in node [config->friend_heli_cond]", path.c_str());
			*err =  errinfo;
			return false;
		}

		iRet = this->InitFriendHeliCfg(elem);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s InitFriendHeliCfg fail %d ", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int FriendGiftConfig::InitOther(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	if (!GetSubNodeValue(data_element, "shou_gift_count_limit", m_other_cfg.receive_gift_count_limit) || m_other_cfg.receive_gift_count_limit < 0 || m_other_cfg.receive_gift_count_limit > FriendGiftParam::FRIEND_GIFT_MAX_GIFT_COUNT)
	{
		return -1;
	}

	if (!GetSubNodeValue(data_element, "add_intimacy", m_other_cfg.add_intimacy) || m_other_cfg.add_intimacy < 0)
	{
		return -2;
	}

	TiXmlElement *Itemelement = data_element->FirstChildElement("gift_item");
	ItemID itemid = 0;
	if (NULL != Itemelement && GetSubNodeValue(Itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid) )
	{
		if (!m_other_cfg.gift_item.ReadConfig(Itemelement))
		{
			return -3;
		}
	}
	else
	{
		return -4;
	}

	if (!GetSubNodeValue(data_element, "free_song_hua_times", m_other_cfg.free_song_hua_times) || m_other_cfg.free_song_hua_times <= 0)
	{
		return -5;
	}
	
	{
		TiXmlElement *Itemelement = data_element->FirstChildElement("free_song_hua_reward");
		ItemID itemid = 0;
		if (NULL != Itemelement && GetSubNodeValue(Itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid) )
		{
			if (!m_other_cfg.free_song_hua_reward.ReadConfig(Itemelement))
			{
				return -6;
			}
		}
		else
		{
			return -7;
		}
	}

	if (!GetSubNodeValue(data_element, "heli_exp", m_other_cfg.heli_exp) || m_other_cfg.heli_exp <= 0)
	{
		return -8;
	}

	if (!GetSubNodeValue(data_element, "heli_notice_time_interval", m_other_cfg.heli_notice_time_interval) || m_other_cfg.heli_notice_time_interval <= 0)
	{
		return -9;
	}

	return 0;
}

int FriendGiftConfig::InitFriendHeliCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}
	
	int index = 0;

	while (NULL != data_element)
	{
		if (index < 0 || index >= FRIENDNUM_HELI_COND_TYPE_MAX_COUNT)
		{
			return -1001;
		}

		FriendHeliCfg & cfg = m_friend_heli_cfg[index];

		if (!GetSubNodeValue(data_element, "type", cfg.type) || cfg.type < 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "value", cfg.value) || cfg.value < 0)
		{
			return -2;
		}
		
		index++;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

bool FriendGiftConfig::IsReqFriendHeli(int type, int value)
{
	for (int i = 0; i < FRIENDNUM_HELI_COND_TYPE_MAX_COUNT; i++)
	{
		if (m_friend_heli_cfg[i].type == type && m_friend_heli_cfg[i].value == value)
		{
			return true;
		}
	}

	return false;
}