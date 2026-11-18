#include "guildbattleconfignew.hpp"
#include "monster/monsterpool.h"
#include "item/itempool.h"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"

GuildBattleConfigNew::GuildBattleConfigNew() : m_warning_interval_s(0)
{
	m_warning_percent_list[0] = GUILD_BATTLE_FLAG_HP_WARNING_20;
	m_warning_percent_list[1] = GUILD_BATTLE_FLAG_HP_WARNING_50;
}

GuildBattleConfigNew::~GuildBattleConfigNew()
{
}

bool GuildBattleConfigNew::Init(const std::string &configname, std::string *err)
{
	char err_info[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if ("" == configname || !document.LoadFile(configname))
	{
		sprintf(err_info,"%s load GuildBattleConfig fail !\n %s",configname.c_str(),document.ErrorDesc());
		*err = err_info;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = configname + " xml root node error";
		return false;
	}

	{	// 其他配置
		TiXmlElement *root_elment = RootElement->FirstChildElement("other");
		if (NULL == root_elment)
		{
			*err = configname + "xml not other node";
			return false;
		}
		iRet = this->InitGuildBattleOtherCfg(root_elment);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitGuildBattleOtherCfg fail %d ", configname.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{	// 个人积分奖励配置
		TiXmlElement *root_element = RootElement->FirstChildElement("personal_credit_reward");
		if (NULL == root_element)
		{
			*err = configname + "xml not personal_credit_reward node";
			return false;
		}

		iRet = this->InitGuildBattlePersonalRewardCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info,"%s InitGuildBattlePersonalRewardCfg fail %d",configname.c_str(),iRet);
			*err = err_info;
			return false;
		}
	}

	{	// 积分排名奖励配置
		TiXmlElement *root_element = RootElement->FirstChildElement("rank_reward");
		if (NULL == root_element)
		{
			*err = configname + "xml not rank_reward node";
			return false;
		}

		iRet =  this->InitGuildBattleRankRewardCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info,"%s InitGuildBattleRankRewardCfg fail %d",configname.c_str(),iRet);
			*err = err_info;
			return false;
		}
	}

	{	// 据点配置
		TiXmlElement *root_element = RootElement->FirstChildElement("point");
		if (NULL == root_element)
		{
			*err = configname + "xml not point node";
			return false;
		}

		iRet = this->InitGuildBattlePointCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitGuildBattlePointCfg fail %d", configname.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{	// 每日奖励
		TiXmlElement *root_element = RootElement->FirstChildElement("daily_reward");
		if (NULL == root_element)
		{
			*err = configname + "xml not daily_reward node";
			return false;
		}

		iRet = this->InitDailyRewardCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitDailyRewardCfg fail %d", configname.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{	// 求救配置
		TiXmlElement *root_element = RootElement->FirstChildElement("sos_cfg");
		if (NULL == root_element)
		{
			*err = configname + "xml not sos_cfg node";
			return false;
		}

		iRet = this->InitSosCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitSosCfg fail %d", configname.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{	// 复活点配置
		TiXmlElement *root_element = RootElement->FirstChildElement("realive_pos_cfg");
		if (NULL == root_element)
		{
			*err = configname + "xml not realive_pos_cfg node";
			return false;
		}

		iRet = this->InitRealivePosCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitRealivePosCfg fail %d", configname.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

int GuildBattleConfigNew::GetGuildBattleEnterInfo(Posi *pos)
{
	if (NULL == pos) return 0;

	int size = static_cast<int>(m_realive_pos_cfg_vec.size());
	if (0 == size)
	{
		return 0;
	}

	*pos = m_realive_pos_cfg_vec[RandomNum(0, size)];

	return m_other_cfg.scene_id;
}

const GuildBattlePersonalRewardCfg * GuildBattleConfigNew::GetPersonalRewardCfg(int require_credit) const
{
	if (require_credit <= 0) return NULL;

	std::map<int,GuildBattlePersonalRewardCfg>::const_iterator iter = m_personal_reward_list.begin();

	for (;iter != m_personal_reward_list.end();iter++)
	{
		if (iter->second.require_credit_min <= require_credit && require_credit <= iter->second.require_credit_max)
		{
			return &iter->second;
		}
	}
 
 	return NULL;
}

const GuildBattlePersonalRewardCfg * GuildBattleConfigNew::GetPersonalRewardCfgByIndex(int index) const
{
	if (index <= 0) return NULL;

	std::map<int,GuildBattlePersonalRewardCfg>::const_iterator iter = m_personal_reward_list.begin();

	for (;iter != m_personal_reward_list.end();iter++)
	{
		if (iter->second.reward_index == index)
		{
			return &iter->second;
		}
	}

	return NULL;
}

const GuildBattleRankRewardCfg * GuildBattleConfigNew::GetRankRewardCfg(int rank)const
{
	if (rank < 0) return NULL;

	const std::map<int, GuildBattleRankRewardCfg>::const_iterator iter = m_rank_reward_list.find(rank);
	if (m_rank_reward_list.end() == iter)
		return NULL;
	
	return &iter->second;
}

const GuildBattlePointCfg * GuildBattleConfigNew::GetGuildBattlePointCfg(int index) const
{
	if (index < 0 || index >= static_cast<int>(m_point_vec.size())) return NULL;

	return &m_point_vec[index];
}

const ItemConfigData * GuildBattleConfigNew::GetDailyReward(int rank)
{
	if (rank <= 0 || rank > GUILD_BATTLE_NEW_REWARD_CITY_COUNT)
	{
		return nullptr;
	}

	return m_daily_reward_item_list[rank - 1];
}

bool GuildBattleConfigNew::IsFlag(int monster_id)
{
	for (auto it = m_point_vec.begin(); it != m_point_vec.end(); ++it)
	{
		if (it->boss_id == monster_id)
		{
			return true;
		}
	}

	return false;
}

int GuildBattleConfigNew::GetSosCost(int times)
{
	if (times < 0 || times >= static_cast<int>(m_sos_cost_cfg_vec.size()))
	{
		return -1;
	}

	return m_sos_cost_cfg_vec[times];
}

Posi GuildBattleConfigNew::GetClosestRealivePos(Posi pos)
{
	Posi result;
	float distance = 999999.0f;	//随便一个很大的数
	for (Posi realive_pos : m_realive_pos_cfg_vec)
	{
		float dist = realive_pos.Dist(pos);
		if (dist < distance)
		{
			distance = dist;
			result = realive_pos;
		}
	}

	return result;
}

bool GuildBattleConfigNew::CheckWarning(int old_percent, int now_percent, int *warning_percent)
{
	for (int i = 0; i < WARNING_HP_LIST_LEN; ++i)
	{
		if (old_percent >= m_warning_percent_list[i] && now_percent < m_warning_percent_list[i])
		{
			if (NULL != warning_percent) *warning_percent = m_warning_percent_list[i];
			return true;
		}
	}

	return false;
}

int GuildBattleConfigNew::InitGuildBattleOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	if(!GetSubNodeValue(dataElement,"scene_id",m_other_cfg.scene_id) || m_other_cfg.scene_id <= 0)
	{
		return -1;
	}
	CheckResourceCenter::Instance().GetSceneCheck()->Add(m_other_cfg.scene_id);

	if (!GetSubNodeValue(dataElement,"realive_pos_x",m_other_cfg.realive_pos.x) || m_other_cfg.realive_pos.x <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement,"realive_pos_y",m_other_cfg.realive_pos.y) || m_other_cfg.realive_pos.y <= 0)
	{
		return -3;
	}

	{
		TiXmlElement *element = dataElement->FirstChildElement("huizhang_extra_reward_list");
		if (NULL == element)
		{
			return -100;
		}

		int i = 0;
		TiXmlElement *item_element = element->FirstChildElement("huizhang_extra_reward");
		while (NULL != item_element)
		{
			if (i >= MAX_ATTACHMENT_ITEM_NUM)
			{
				return -101 - i;
			}

			if (!m_other_cfg.huizhang_extra_reward[i].ReadConfig(item_element))
			{
				return - 151 - i;
			}

			i++;
			m_other_cfg.huizhang_extra_reward_item_count++;
			item_element = item_element->NextSiblingElement();
		}
	}

	if (!GetSubNodeValue(dataElement, "lucky_interval", m_other_cfg.lucky_interval) || m_other_cfg.lucky_interval <= 0)
	{
		return -4;
	}

	{
		TiXmlElement *Itemelement = dataElement->FirstChildElement("lucky_item");
		ItemID itemid = 0;
		if (NULL != Itemelement && GetSubNodeValue(Itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid) )
		{
			if (!m_other_cfg.lucky_item.ReadConfig(Itemelement))
			{
				return -5;
			}

		}else
		{
			return -6;
		}
	}

	if (!GetSubNodeValue(dataElement, "luck_people", m_other_cfg.luck_people_num) || m_other_cfg.luck_people_num <= 0)
	{
		return -7;
	}

	if (!GetSubNodeValue(dataElement, "get_score_interva", m_other_cfg.get_score_interva) || m_other_cfg.get_score_interva < 0)
	{
		return -8;
	}

	if (!GetSubNodeValue(dataElement, "point_guild_score", m_other_cfg.point_guild_score) || m_other_cfg.point_guild_score < 0)
	{
		return -9;
	}

	if (!GetSubNodeValue(dataElement, "point_person_score", m_other_cfg.point_person_score) || m_other_cfg.point_person_score < 0)
	{
		return -10;
	}

	if (!GetSubNodeValue(dataElement, "big_point_guild_score", m_other_cfg.big_point_guild_score) || m_other_cfg.big_point_guild_score < 0)
	{
		return -11;
	}

	if (!GetSubNodeValue(dataElement, "big_point_personscore", m_other_cfg.big_point_personscore) || m_other_cfg.big_point_personscore < 0)
	{
		return -12;
	}

	if (!GetSubNodeValue(dataElement, "hurt_point_score", m_other_cfg.hurt_point_score) || m_other_cfg.hurt_point_score < 0)
	{
		return -13;
	}

	if (!GetSubNodeValue(dataElement, "kill_score", m_other_cfg.kill_score) || m_other_cfg.kill_score < 0)
	{
		return -14;
	}

	if (!GetSubNodeValue(dataElement, "assist_score", m_other_cfg.assist_score) || m_other_cfg.assist_score < 0)
	{
		return -15;
	}

	if (!GetSubNodeValue(dataElement, "recalc_time", m_other_cfg.recalc_time) || m_other_cfg.recalc_time < 0)
	{
		return -16;
	}

	if (!GetSubNodeValue(dataElement, "shield_times", m_other_cfg.shield_times) || m_other_cfg.shield_times < 0)
	{
		return -16;
	}

	if (!GetSubNodeValue(dataElement, "mount_special_image_id", m_other_cfg.mount_special_image_id) || m_other_cfg.mount_special_image_id < 0)
	{
		return -17;
	}

	if (!GetSubNodeValue(dataElement, "warning_interval_s", m_warning_interval_s) || m_warning_interval_s < 0)
	{
		return -18;
	}

	return 0;
}

int GuildBattleConfigNew::InitGuildBattlePersonalRewardCfg(TiXmlElement *RootElemen)
{
	TiXmlElement *dataElement = RootElemen->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_require_credit_min = 0;
	int last_index = 0;
	
	while(NULL != dataElement)
	{
		int require_credit_min = 0;
		if (!GetSubNodeValue(dataElement, "reward_credit_min" ,require_credit_min) || require_credit_min < 0 || require_credit_min <= last_require_credit_min)
		{
			return -1;
		}

		if (m_personal_reward_list.end() != m_personal_reward_list.find(require_credit_min))
		{
			return -100;
		}

		GuildBattlePersonalRewardCfg &cfg = m_personal_reward_list[require_credit_min];
		cfg.require_credit_min = require_credit_min;
		last_require_credit_min = require_credit_min;

		if (!GetSubNodeValue(dataElement,"require_credit_max",cfg.require_credit_max) || cfg.require_credit_max <= 0 || cfg.require_credit_min > cfg.require_credit_max)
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

				if (!cfg.reward_item[i].ReadConfig(item_element))
				{
					return - 151 - i;
				}

				i++;
				item_element = item_element->NextSiblingElement();
			}
		}

		if (!GetSubNodeValue(dataElement,"banggong",cfg.banggong) || cfg.banggong < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement,"reward_index",cfg.reward_index) || cfg.reward_index <= 0 || cfg.reward_index > 31 || cfg.reward_index < last_index)
		{
			return -4;
		}
		last_index = cfg.reward_index;
		
		if (!GetSubNodeValue(dataElement,"shengwang",cfg.shengwang) || cfg.shengwang < 0)
		{
			return -5;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildBattleConfigNew::InitGuildBattleRankRewardCfg(TiXmlElement *RootElemen)
{
	TiXmlElement *dataElement = RootElemen->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_rank = 0;
	while(NULL != dataElement)
	{
		int rank;
		if (!GetSubNodeValue(dataElement,"rank",rank) || rank < 0 || rank < last_rank)
		{
			return -1;
		}

		if (m_rank_reward_list.end() != m_rank_reward_list.find(rank))
		{
			return -100;
		}

		GuildBattleRankRewardCfg &cfg = m_rank_reward_list[rank];
		cfg.rank = rank;
		last_rank = rank;

		if (!GetSubNodeValue(dataElement,"base_role_exp",cfg.base_role_exp) || cfg.base_role_exp < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement,"banggong",cfg.banggong) || cfg.banggong < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement,"shengwang",cfg.shengwang) || cfg.shengwang < 0)
		{
			return -6;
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

				if (!cfg.reward_item[i].ReadConfig(item_element))
				{
					return - 151 - i;
				}

				i++;
				cfg.reward_item_count++;
				item_element = item_element->NextSiblingElement();
			}
		}

		dataElement = dataElement->NextSiblingElement();
	}
	
	return 0;
}

int GuildBattleConfigNew::InitGuildBattlePointCfg(TiXmlElement *RootElemen)
{
	TiXmlElement *dataElement = RootElemen->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}
	
	while (NULL != dataElement)
	{

		GuildBattlePointCfg point_cfg;

		if (!GetSubNodeValue(dataElement, "boss_id", point_cfg.boss_id) || !MONSTERPOOL->IsMonsterExist(point_cfg.boss_id))
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "pos_x", point_cfg.realive_pos.x) || point_cfg.realive_pos.x < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", point_cfg.realive_pos.y) || point_cfg.realive_pos.y < 0)
		{
			return -3;
		}

		m_point_vec.push_back(point_cfg);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildBattleConfigNew::InitDailyRewardCfg(TiXmlElement *RootElemen)
{
	TiXmlElement *dataElement = RootElemen->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int rank = 0;
		if (!GetSubNodeValue(dataElement, "rank", rank) || rank <= 0 || rank > GUILD_BATTLE_NEW_REWARD_CITY_COUNT)
		{
			return -1;
		}

		int item_count = ItemConfigData::ReadConfigList(dataElement, "reward_item", m_daily_reward_item_list[rank - 1], MAX_ATTACHMENT_ITEM_NUM);
		if (item_count < 0)
		{
			return -100 - item_count;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildBattleConfigNew::InitSosCfg(TiXmlElement *RootElemen)
{
	TiXmlElement *dataElement = RootElemen->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int times = -1;
		if (!GetSubNodeValue(dataElement, "times", times) || times < 0 || times != static_cast<int>(m_sos_cost_cfg_vec.size()))
		{
			return -1;
		}

		int cost = -1;
		if (!GetSubNodeValue(dataElement, "cost", cost) || cost < 0)
		{
			return -2;
		}

		m_sos_cost_cfg_vec.push_back(cost);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildBattleConfigNew::InitRealivePosCfg(TiXmlElement *RootElemen)
{
	TiXmlElement *dataElement = RootElemen->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		Posi pos;
		if (!GetSubNodeValue(dataElement, "realive_pos_x", pos.x) || pos.x < 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "realive_pos_y", pos.y) || pos.y < 0)
		{
			return -2;
		}

		m_realive_pos_cfg_vec.push_back(pos);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}