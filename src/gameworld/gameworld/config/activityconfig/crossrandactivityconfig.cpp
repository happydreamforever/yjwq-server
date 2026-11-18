#include "crossrandactivityconfig.hpp"
#include "gamecommon.h"
#include "servercommon/servercommon.h"
#include "item/itempool.h"
#include "servercommon/configcommon.h"

#include <string>
#include "config/logicconfigmanager.hpp"
#include "config/sharedconfig/sharedconfig.h"
#include "scene/activityshadow/activityshadow.hpp"

CrossRandActivityConfig::CrossRandActivityConfig() : m_chongzhi_rank_max_rank(0)
{
}

CrossRandActivityConfig::~CrossRandActivityConfig()
{

}

bool CrossRandActivityConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char errinfo[1024] = {0};
	TiXmlDocument document;

	if (path == "" || !document.LoadFile(path))
	{
		*err = path + "：Load CrossRandActivityConfig Error,\n" + document.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	{
		// 其他配置
		TiXmlElement *root_element = RootElement->FirstChildElement("other");
		if (NULL == root_element)
		{
			*err = path + ": xml no other node";
			return false;
		}

		iRet = this->InitOtherCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOtherCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 充值排行配置
		TiXmlElement *root_element = RootElement->FirstChildElement("chongzhi_rank");
		if (NULL == root_element)
		{
			*err = path + ": xml no chongzhi_rank node";
			return false;
		}

		iRet = this->InitChongzhiRankCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitChongzhiRankCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

const CrossRandActivityChongzhiRankConfig * CrossRandActivityConfig::GetChongzhiRankCfg(int rank, long long total_chongzhi)
{
	if (rank <= 0 || rank > m_chongzhi_rank_max_rank || rank > CROSS_RA_CHONGZHI_RANK_MAX_RANK)
	{
		return NULL;
	}

	CrossRandActivityChongzhiRankConfig * rank_cfg = NULL;
	for (int tmp_rank = rank; tmp_rank <= m_chongzhi_rank_max_rank && tmp_rank <= CROSS_RA_CHONGZHI_RANK_MAX_RANK; ++ tmp_rank)
	{
		if (total_chongzhi >= m_chongzhi_rank_cfg_list[tmp_rank].need_total_chongzhi)
		{
			rank_cfg = &m_chongzhi_rank_cfg_list[tmp_rank];
			break;
		}
	}

	return rank_cfg;
}

int CrossRandActivityConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	return 0;
}

int CrossRandActivityConfig::InitChongzhiRankCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	m_chongzhi_rank_max_rank = 0;

	while (NULL != data_element)
	{
		if (m_chongzhi_rank_max_rank >= CROSS_RA_CHONGZHI_RANK_MAX_RANK)
		{
			break;
		}

		int rank = 0;
		if (!GetSubNodeValue(data_element, "rank", rank) || rank != m_chongzhi_rank_max_rank + 1)
		{
			return -1;
		}

		CrossRandActivityChongzhiRankConfig &cfg_item = m_chongzhi_rank_cfg_list[rank];
		cfg_item.rank = rank;
		m_chongzhi_rank_max_rank = rank;

		if (!GetSubNodeValue(data_element, "need_total_chongzhi", cfg_item.need_total_chongzhi) || cfg_item.need_total_chongzhi < 0)
		{
			return -2;
		}

		{
			TiXmlElement *reward_item = data_element->FirstChildElement("join_reward_item");
			if (NULL == reward_item)
			{
				return -3;
			}

			if (!cfg_item.rank_join_reward_item.ReadConfig(reward_item))
			{
				return -4;
			}
		}

		{
			TiXmlElement *reward_item = data_element->FirstChildElement("person_reward_item");
			if (NULL != reward_item)
			{
				if (!cfg_item.personal_reward_item.ReadConfig(reward_item))
				{
					// 读取出错不要返回，直接置为无效数据就行
					cfg_item.personal_reward_item.item_id = 0;
					cfg_item.personal_reward_item.is_bind = true;
					cfg_item.personal_reward_item.num = 0;
				}
			}
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

