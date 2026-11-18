#include "guildactivityconfig.hpp"
#include "item/itempool.h"
#include "monster/monsterpool.h"
#include "checkresourcecenter.hpp"

GuildActivityConfig::GuildActivityConfig() :m_boss_max_count(0), m_boss_gather_cfg_count(0), m_signin_cfg_count(0), m_tianci_tongbi_last_time(0), m_tianci_tongbi_standy_time(0), m_tianci_tongbi_max_npc_touch_distance(0),
m_tianci_tongbi_flush_bigcoin_need_maturity(0), m_tianci_tongbi_flush_big_coin_num(0), m_tianci_tongbi_gold_bind_num(0), m_tianci_tongbi_bigcoin_gather_id(0),
m_tianci_tongbi_npc_pos(0, 0), m_tianci_tongbi_acquire_gold_bind_limit(0), m_tianci_tongbi_gather_refresh_pos_count(0), m_tianci_tongbi_bigcoin_flush_pos_count(0), m_tianci_tongbi_bigcoin_flush_pos_total_rate(0)
{
}

GuildActivityConfig::~GuildActivityConfig()
{

}

bool GuildActivityConfig::Init(const std::string &configname, std::string *err)
{
	int iRet = 0;
	char errinfo[1024] = { 0 };

	TiXmlDocument document;
	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo, "Load Guild config [%s] Error.%s", configname.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		sprintf(errinfo, "Load Guild config [%s] Error.cannot find root node.", configname.c_str());
		*err = errinfo;
		return false;
	}

	{
		TiXmlElement *bossElement = RootElement->FirstChildElement("other");
		if (NULL == bossElement)
		{
			*err = configname + ": no xml node [config->other]";
			return false;
		}

		iRet = this->InitOtherCfg(bossElement);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s : InitOtherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *bossElement = RootElement->FirstChildElement("boss_cfg");
		if (NULL == bossElement)
		{
			*err = configname + ": no xml node [config->boss_cfg]";
			return false;
		}

		iRet = this->InitBossCfg(bossElement);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s : InitBossCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *bossElement = RootElement->FirstChildElement("boss_gather_cfg");
		if (NULL == bossElement)
		{
			*err = configname + ": no xml node [config->boss_gather_cfg]";
			return false;
		}

		iRet = this->InitBossGatherCfg(bossElement);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s : InitBossGatherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *SignElement = RootElement->FirstChildElement("signin_cfg");
		if (NULL == SignElement)
		{
			*err = configname + ": no xml node [config->signin_cfg]";
			return false;
		}

		iRet = this->InitSigninCfg(SignElement);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s : InitSigninCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *TianCiTongBiElement = RootElement->FirstChildElement("guild_tianci_tongbi_gather");
		if (NULL == TianCiTongBiElement)
		{
			*err = configname + ": no xml node [config->guild_tianci_tongbi_gather]";
			return false;
		}

		iRet = this->InitTianCiTongBiGather(TianCiTongBiElement);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s : InitTianCiTongBiGather failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *TianCiTongBiCoinPosListElement = RootElement->FirstChildElement("guild_tianci_tongbi_coin_pos_list");
		if (NULL == TianCiTongBiCoinPosListElement)
		{
			*err = configname + ": no xml node [config->guild_tianci_tongbi_coin_pos_list]";
			return false;
		}

		iRet = this->InitTianCiTongBiBigCoinFlushPos(TianCiTongBiCoinPosListElement);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s : InitTianCiTongBiBigCoinFlushPos failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *TianCiTongBiGatherRefreshPosElement = RootElement->FirstChildElement("guild_tianci_tongbi_gather_refresh_pos");
		if (NULL == TianCiTongBiGatherRefreshPosElement)
		{
			*err = configname + ": no xml node [config->guild_tianci_tongbi_gather_refresh_pos]";
			return false;
		}

		iRet = this->InitTianCiTongBiGatherRefreshPos(TianCiTongBiGatherRefreshPosElement);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s : InitTianCiTongBiGatherRefreshPos failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int GuildActivityConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	if (!GetSubNodeValue(data_element, "boss_super_call_gold", m_other_cfg.boss_super_call_gold) || m_other_cfg.boss_super_call_gold <= 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(data_element, "boss_normal_call_max_count", m_other_cfg.boss_normal_call_max_count) || m_other_cfg.boss_normal_call_max_count < 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(data_element, "boss_super_call_max_count", m_other_cfg.boss_super_call_max_count) || m_other_cfg.boss_super_call_max_count < 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(data_element, "boss_uplevel_item_id", m_other_cfg.boss_uplevel_item_id) || NULL == ITEMPOOL->GetItem(m_other_cfg.boss_uplevel_item_id))
	{
		return -4;
	}

	if (!GetSubNodeValue(data_element, "boss_uplevel_item_exp", m_other_cfg.boss_uplevel_item_exp) || m_other_cfg.boss_uplevel_item_exp <= 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(data_element, "signin_gongxian", m_other_cfg.signin_gongxian) || m_other_cfg.signin_gongxian < 0)
	{
		return -40;
	}

	if (!GetSubNodeValue(data_element, "signin_gold_bind", m_other_cfg.signin_gold_bind) || m_other_cfg.signin_gold_bind < 0)
	{
		return -41;
	}

	if (!GetSubNodeValue(data_element, "signin_title_need_num", m_other_cfg.signin_title_need_num) || m_other_cfg.signin_title_need_num < 0)
	{
		return -42;
	}

	int is_open = 0;
	if (!GetSubNodeValue(data_element, "signin_is_open", is_open) || is_open < 0)
	{
		return -42;
	}
	m_other_cfg.signin_is_open = (0 != is_open);

	if (!GetSubNodeValue(data_element, "signin_need_level", m_other_cfg.signin_need_level) || m_other_cfg.signin_need_level < 0)
	{
		return -43;
	}

	if (!GetSubNodeValue(data_element, "guild_tianci_tongbi_last_time", m_tianci_tongbi_last_time) || m_tianci_tongbi_last_time <= 0)
	{
		return -44;
	}

	if (!GetSubNodeValue(data_element, "guild_tianci_tongbi_standy_s", m_tianci_tongbi_standy_time) || m_tianci_tongbi_standy_time < 0)
	{
		return -45;
	}

	if (!GetSubNodeValue(data_element, "guild_tianci_tongbi_refresh_coin_need_maturity", m_tianci_tongbi_flush_bigcoin_need_maturity) || m_tianci_tongbi_flush_bigcoin_need_maturity <= 0)
	{
		return -47;
	}

	if (!GetSubNodeValue(data_element, "guild_tianci_tongbi_refresh_coin_num", m_tianci_tongbi_flush_big_coin_num) || m_tianci_tongbi_flush_big_coin_num <= 0)
	{
		return -48;
	}

	if (!GetSubNodeValue(data_element, "tianci_tongbi_bigcoin_gather_id", m_tianci_tongbi_bigcoin_gather_id) || m_tianci_tongbi_bigcoin_gather_id < 0)
	{
		return -49;
	}

	if (!GetSubNodeValue(data_element, "guild_tianci_tongbi_reward_num_bigcoin", m_tianci_tongbi_gold_bind_num) || m_tianci_tongbi_gold_bind_num <= 0)
	{
		return -50;
	}

	if (!GetSubNodeValue(data_element, "guild_tianci_tongbi_commit_gather_npc_pos_x", m_tianci_tongbi_npc_pos.x) || m_tianci_tongbi_npc_pos.x <= 0)
	{
		return -52;
	}

	if (!GetSubNodeValue(data_element, "guild_tianci_tongbi_commit_gather_npc_pos_y", m_tianci_tongbi_npc_pos.y) || m_tianci_tongbi_npc_pos.y <= 0)
	{
		return -53;
	}

	if (!GetSubNodeValue(data_element, "tianci_tongbi_max_npc_touch_distance", m_tianci_tongbi_max_npc_touch_distance) || m_tianci_tongbi_max_npc_touch_distance < 0)
	{
		return -54;
	}

	if (!GetSubNodeValue(data_element, "tianci_tongbi_gold_bind_limit", m_tianci_tongbi_acquire_gold_bind_limit) || m_tianci_tongbi_acquire_gold_bind_limit < 0)
	{
		return -55;
	}

	{
		TiXmlElement *element = data_element->FirstChildElement("signin_item_list");
		if (NULL == element)
		{
			return -100;
		}

		int i = 0;
		TiXmlElement *item_element = element->FirstChildElement("signin_item");
		while (NULL != item_element)
		{
			if (i >= MAX_ATTACHMENT_ITEM_NUM)
			{
				return -101 - i;
			}

			if (!m_other_cfg.signin_item[i].ReadConfig(item_element))
			{
				if (0 == m_other_cfg.signin_item[i].item_id)
				{
					break;
				}

				return -151 - i;
			}

			i++;
			item_element = item_element->NextSiblingElement();
		}
	}

	return 0;
}

int GuildActivityConfig::InitBossCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	int boss_level = 0;
	while (NULL != data_element)
	{
		if (!GetSubNodeValue(data_element, "boss_level", boss_level) || boss_level < 0 || boss_level >= GUILD_BOSS_MAX_LEVEL)
		{
			return -1;
		}
		GuildBossConfig &cfg = m_boss_cfg_list[boss_level];
		cfg.level = boss_level;

		if (!GetSubNodeValue(data_element, "uplevel_exp", cfg.uplevel_exp) || cfg.uplevel_exp < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "boss_id", cfg.boss_id) || !MONSTERPOOL->IsMonsterExist(cfg.boss_id))
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "pos_x", cfg.pos.x) || cfg.pos.x <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "pos_y", cfg.pos.y) || cfg.pos.y <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "totem_exp_reward", cfg.totem_exp_reward) || cfg.totem_exp_reward < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "boss_gather_bind_gold", cfg.boss_gather_bind_gold) || cfg.boss_gather_bind_gold < 0)
		{
			return -7;
		}

		{
			TiXmlElement *item_element = data_element->FirstChildElement("boss_gather_reward_item");
			if (NULL == item_element || !cfg.boss_gather_reward_item.ReadConfig(item_element))
			{
				return -101;
			}
		}

		{
			TiXmlElement *item_element = data_element->FirstChildElement("normal_item_reward");
			if (NULL == item_element || !cfg.normal_item_reward.ReadConfig(item_element))
			{
				return -101;
			}
		}

		{
			TiXmlElement *item_element = data_element->FirstChildElement("super_item_reward");
			if (NULL == item_element || !cfg.super_item_reward.ReadConfig(item_element))
			{
				return -102;
			}
		}

		{
			TiXmlElement *item_element = data_element->FirstChildElement("super_call_item_reward");
			if (NULL == item_element || !cfg.super_call_item_reward.ReadConfig(item_element))
			{
				return -103;
			}
		}

		m_boss_max_count++;
		data_element = data_element->NextSiblingElement();
	}

	if (m_boss_max_count < 2)
	{
		return -7;
	}

	return 0;
}

int GuildActivityConfig::InitBossGatherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	m_boss_gather_cfg_count = 0;
	while (NULL != data_element)
	{
		if (m_boss_gather_cfg_count >= MAX_GUILD_BOSS_GATHER_COUNT)
		{
			return -100;
		}

		GuildBossGatherConfig &cfg = m_boss_gather_cfg_list[m_boss_gather_cfg_count];

		if (!GetSubNodeValue(data_element, "gather_id", cfg.gather_id) || cfg.gather_id <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "pos_x", cfg.pos.x) || cfg.pos.x <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "pos_y", cfg.pos.y) || cfg.pos.y <= 0)
		{
			return -3;
		}

		m_boss_gather_cfg_count++;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int GuildActivityConfig::InitSigninCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	m_signin_cfg_count = 0;
	int last_need_count = 0;
	while (NULL != dataElement)
	{
		if (m_signin_cfg_count >= GUILD_MAX_SIGN_IN_CFG_COUNT)
		{
			return -1001;
		}

		int index = 0;
		if (!GetSubNodeValue(dataElement, "index", index) || index < 0 || index != m_signin_cfg_count)
		{
			return -1002;
		}

		GuildSigninCfg &cfg = m_signin_cfg[index];
		cfg.index = index;

		if (!GetSubNodeValue(dataElement, "need_count", cfg.need_count) || cfg.need_count <= last_need_count)
		{
			return -1003;
		}
		last_need_count = cfg.need_count;

		{
			TiXmlElement *item_element = dataElement->FirstChildElement("reward_item");
			if (NULL == item_element || !cfg.reward_item.ReadConfig(item_element))
			{
				return -101;
			}
		}

		++m_signin_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildActivityConfig::InitTianCiTongBiGather(TiXmlElement * RootElement)
{

	int gather_type = GUILD_TIANCI_TONGBI_GATHER_TYPE_INVALID + 1;
	TiXmlElement *DataElement = RootElement->FirstChildElement("data");
	while (NULL != DataElement)
	{
		if (gather_type >= GUILD_TIANCI_TONGBI_GATHER_TYPE_MAX)
		{
			return -1;
		}

		if (!GetSubNodeValue(DataElement, "gather_id", m_tianci_tongbi_gather_list[gather_type].gather_id) || m_tianci_tongbi_gather_list[gather_type].gather_id <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(DataElement, "rate", m_tianci_tongbi_gather_list[gather_type].rate) || m_tianci_tongbi_gather_list[gather_type].rate <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(DataElement, "reward_item_num", m_tianci_tongbi_gather_list[gather_type].reward_mojing_num) || m_tianci_tongbi_gather_list[gather_type].reward_mojing_num <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(DataElement, "reward_maturity", m_tianci_tongbi_gather_list[gather_type].reward_maturity) || m_tianci_tongbi_gather_list[gather_type].reward_maturity <= 0)
		{
			return -6;
		}

		++gather_type;
		DataElement = DataElement->NextSiblingElement();
	}

	return 0;
}

int GuildActivityConfig::InitTianCiTongBiGatherRefreshPos(TiXmlElement * RootElement)
{
	m_tianci_tongbi_gather_refresh_pos_count = 0;

	TiXmlElement *DataElement = RootElement->FirstChildElement("data");
	while (NULL != DataElement)
	{
		if (m_tianci_tongbi_gather_refresh_pos_count >= GUILD_TIANCI_TONGBI_BIGCOIN_FLUSH_POS_MAX)
		{
			return -1;
		}

		TianCiTongBiGatherRefreshPos &flush_pos = m_tianci_tongbi_gather_refresh_pos_list[m_tianci_tongbi_gather_refresh_pos_count];

		if (!GetSubNodeValue(DataElement, "guild_tianci_tongbi_gather_pos_x", flush_pos.pos_x) || flush_pos.pos_x <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(DataElement, "guild_tianci_tongbi_gather_pos_y", flush_pos.pos_y) || flush_pos.pos_y <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(DataElement, "gather_id", flush_pos.gather_id) || flush_pos.gather_id <= 0)
		{
			return -4;
		}

		++m_tianci_tongbi_gather_refresh_pos_count;
		DataElement = DataElement->NextSiblingElement();
	}

	return 0;

}

int GuildActivityConfig::InitTianCiTongBiBigCoinFlushPos(TiXmlElement * RootElement)
{
	m_tianci_tongbi_bigcoin_flush_pos_count = 0;

	TiXmlElement *DataElement = RootElement->FirstChildElement("data");
	while (NULL != DataElement)
	{
		if (m_tianci_tongbi_bigcoin_flush_pos_count >= GUILD_TIANCI_TONGBI_BIGCOIN_FLUSH_POS_MAX)
		{
			return -1;
		}

		TianCiTongBiBigCoinFlushPos &flush_pos = m_tianci_tongbi_bigcoin_flush_pos_list[m_tianci_tongbi_bigcoin_flush_pos_count];

		if (!GetSubNodeValue(DataElement, "x", flush_pos.pos_x) || flush_pos.pos_x <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(DataElement, "y", flush_pos.pos_y) || flush_pos.pos_y <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(DataElement, "rand_dis", flush_pos.range) || flush_pos.range <= 0)
		{
			return -4;
		}

		flush_pos.rate = flush_pos.range * flush_pos.range;
		m_tianci_tongbi_bigcoin_flush_pos_total_rate += flush_pos.rate;

		++m_tianci_tongbi_bigcoin_flush_pos_count;
		DataElement = DataElement->NextSiblingElement();
	}

	return 0;
}


const GuildBossConfig * GuildActivityConfig::GetBossCfg(int boss_level)
{
	if (boss_level < 0 || boss_level >= GUILD_BOSS_MAX_LEVEL || m_boss_cfg_list[boss_level].level != boss_level)
	{
		return NULL;
	}

	return &m_boss_cfg_list[boss_level];
}

const GuildBossGatherConfig * GuildActivityConfig::GetBossGatherCfg(int index)
{
	if (index < 0 || index >= MAX_GUILD_BOSS_GATHER_COUNT)
	{
		return NULL;
	}

	return &m_boss_gather_cfg_list[index];
}

const GuildBossGatherConfig * GuildActivityConfig::GetBossGatherCfgByGatherID(int gather_id)
{
	for (int i = 0; i < m_boss_gather_cfg_count && i < MAX_GUILD_BOSS_GATHER_COUNT; ++i)
	{
		if (m_boss_gather_cfg_list[i].gather_id == gather_id)
		{
			return &m_boss_gather_cfg_list[i];
		}
	}

	return nullptr;
}

const GuildSigninCfg * GuildActivityConfig::GetSigninCfg(int index) const
{
	if (index < 0 || index >= m_signin_cfg_count || m_signin_cfg[index].index != index)
	{
		return NULL;
	}

	return  &m_signin_cfg[index];
}

int GuildActivityConfig::RandTianCiTongBiGatherId()
{
	int total_rate = 0;
	for (int i = GUILD_TIANCI_TONGBI_GATHER_TYPE_INVALID + 1; i < GUILD_TIANCI_TONGBI_GATHER_TYPE_MAX; i++)
	{
		total_rate += m_tianci_tongbi_gather_list[i].rate;
	}

	if (total_rate <= 0) return 0;

	int rand_rate = rand() % total_rate;
	for (int i = GUILD_TIANCI_TONGBI_GATHER_TYPE_INVALID + 1; i < GUILD_TIANCI_TONGBI_GATHER_TYPE_MAX; i++)
	{
		if (rand_rate <= m_tianci_tongbi_gather_list[i].rate)
		{
			return m_tianci_tongbi_gather_list[i].gather_id;
		}

		rand_rate -= m_tianci_tongbi_gather_list[i].rate;
	}

	return 0;
}

int GuildActivityConfig::GetTianCiTongBiGatherType(int gather_id)
{
	for (int i = GUILD_TIANCI_TONGBI_GATHER_TYPE_INVALID + 1; i < GUILD_TIANCI_TONGBI_GATHER_TYPE_MAX; i++)
	{
		if (gather_id == m_tianci_tongbi_gather_list[i].gather_id)
		{
			return i;
		}
	}

	return GUILD_TIANCI_TONGBI_GATHER_TYPE_INVALID;
}

TianCiTongBiGather * GuildActivityConfig::GetTianCiTongBiGatherReward(int gather_type)
{
	//if (NULL == reward_mojing || NULL == reward_maturity) return nullptr;

	if (gather_type < GUILD_TIANCI_TONGBI_GATHER_TYPE_INVALID || gather_type >= GUILD_TIANCI_TONGBI_GATHER_TYPE_MAX) return nullptr;

	//*reward_mojing = m_tianci_tongbi_gather_list[gather_type].reward_item_num;
	//*reward_maturity = m_tianci_tongbi_gather_list[gather_type].reward_maturiy;

	return &m_tianci_tongbi_gather_list[gather_type];
}

TianCiTongBiGatherRefreshPos *GuildActivityConfig::GetTianCiTongBiGatherPos(int &gather_pos_num)
{
	if (m_tianci_tongbi_gather_refresh_pos_count > 0 && m_tianci_tongbi_gather_refresh_pos_count <= GUILD_TIANCI_TONGBI_GATHER_REFRESH_POS_MAX)
	{
		//int index = rand() % m_tianci_tongbi_gather_refresh_pos_count;
		//
		//pos_x = m_tianci_tongbi_gather_refresh_pos_list[index].pos_x;
		//pos_y = m_tianci_tongbi_gather_refresh_pos_list[index].pos_y;
		//range = m_tianci_tongbi_gather_refresh_pos_list[index].gather_id;
		gather_pos_num = m_tianci_tongbi_gather_refresh_pos_count;

		return m_tianci_tongbi_gather_refresh_pos_list;
	}

	return nullptr;
}

bool GuildActivityConfig::GetTianCiTongBiBigCoinPos(int & pos_x, int & pos_y, int & range)
{
	if (m_tianci_tongbi_bigcoin_flush_pos_count <= 0) return false;

	if (m_tianci_tongbi_bigcoin_flush_pos_total_rate <= 0) return false;
	int rand_rate = rand() % m_tianci_tongbi_bigcoin_flush_pos_total_rate;
	int rand_index = 0;

	for (int i = 0; i < m_tianci_tongbi_bigcoin_flush_pos_count && i < GUILD_TIANCI_TONGBI_BIGCOIN_FLUSH_POS_MAX; i++)
	{
		if (rand_rate <= m_tianci_tongbi_bigcoin_flush_pos_list[i].rate)
		{
			rand_index = i;
			break;
		}
		else
		{
			rand_rate -= m_tianci_tongbi_bigcoin_flush_pos_list[i].rate;
		}
	}

	if (0 <= rand_index && rand_index < GUILD_TIANCI_TONGBI_BIGCOIN_FLUSH_POS_MAX)
	{
		pos_x = m_tianci_tongbi_bigcoin_flush_pos_list[rand_index].pos_x;
		pos_y = m_tianci_tongbi_bigcoin_flush_pos_list[rand_index].pos_y;
		range = m_tianci_tongbi_bigcoin_flush_pos_list[rand_index].range;

		return true;
	}

	return false;
}

int GuildActivityConfig::GetTianCiTreeNpcInfo(Posi &pos)
{
	pos.x = m_tianci_tongbi_npc_pos.x;
	pos.y = m_tianci_tongbi_npc_pos.y;

	return 0;
}

