#include "gongchengzhanconfig.hpp"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"
#include "monster/monsterpool.h"
#include "item/itempool.h"
#include "scene/scene.h"
#include "item/itembase.h"
#include "item/expense/norexitem.hpp"
#include "scene/sceneregister/sceneregister.hpp"

GongChengZhanConfig::GongChengZhanConfig()
{

}

GongChengZhanConfig::~GongChengZhanConfig()
{

}

bool GongChengZhanConfig::Init(const std::string &path, std::string *err)
{
	char errinfo[1024] = {0};

	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		*err = path + "：Load GongChengZhanConfig Error, " + document.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	int iRet = 0;

	{
		TiXmlElement *elem = RootElement->FirstChildElement("zhangong_reward");
		if (NULL == elem)
		{
			sprintf(errinfo,"%s:xml node error in node [config->zhangong_reward]", path.c_str());
			*err =  errinfo;
			return false;
		}

		iRet = this->InitZhangongReward(elem);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s InitZhangongReward fail %d ", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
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
		TiXmlElement *elem = RootElement->FirstChildElement("day_reward");
		if (NULL == elem)
		{
			sprintf(errinfo,"%s:xml node error in node [config->day_reward]", path.c_str());
			*err =  errinfo;
			return false;
		}

		iRet = this->InitDailyReward(elem);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s InitDailyReward fail %d ", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *elem = RootElement->FirstChildElement("worship_exp");
		if (NULL == elem)
		{
			sprintf(errinfo, "%s:xml node error in node [config->worship_exp]", path.c_str());
			*err = errinfo;
			return false;
		}

		iRet = this->InitWorshipCfg(elem);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s InitWorshipCfg fail %d ", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *elem = RootElement->FirstChildElement("sos_cfg");
		if (NULL == elem)
		{
			sprintf(errinfo, "%s:xml node error in node [config->sos_cfg]", path.c_str());
			*err = errinfo;
			return false;
		}

		iRet = this->InitSosCfg(elem);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s InitSosCfg fail %d ", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int GongChengZhanConfig::InitZhangongReward(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int last_zhangong = -1;
	while (NULL != data_element)
	{
		int zhangong = 0;
		if (!GetSubNodeValue(data_element, "zhangong", zhangong) || (zhangong < last_zhangong))
		{
			return -1;
		}
		last_zhangong = zhangong;

		GczZhangongRewardItemCfg item_cfg;

		item_cfg.zhangong = zhangong;

		if (!GetSubNodeValue(data_element, "sheng_wang", item_cfg.shengwang_reward) || item_cfg.shengwang_reward < 0)
		{
			return -2;
		}

		{
			TiXmlElement * item_list_element = data_element->FirstChildElement("reward_item_list");
			if (NULL == item_list_element) return -3;

			TiXmlElement * item_element = item_list_element->FirstChildElement("reward_item");
			if (NULL == item_element) return -4;

			int count = 0;
			while (NULL != item_element)
			{
				if (count >= MAX_ATTACHMENT_ITEM_NUM) return -5;

				if (!item_cfg.reward_item_list[count].ReadConfig(item_element)) return -6;

				count++;

				item_element = item_element->NextSiblingElement();
			}
		}

		m_zhangong_reward_vec.push_back(item_cfg);

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int GongChengZhanConfig::InitOther(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	if (!GetSubNodeValue(data_element, "scene_id", m_other_cfg.scene_id) || m_other_cfg.scene_id < 0)
	{
		return -1;
	}

	CheckResourceCenter::Instance().GetSceneCheck()->Add(m_other_cfg.scene_id);

	if (!GetSubNodeValue(data_element, "zhangong_rank_refresh_time", m_other_cfg.zhangong_rank_refresh_time) || m_other_cfg.zhangong_rank_refresh_time < 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(data_element, "boss1_id", m_other_cfg.boss1_id) || !MONSTERPOOL->IsMonsterExist(m_other_cfg.boss1_id))
	{
		return -2;
	}

	if (!GetSubNodeValue(data_element, "boos1_x", m_other_cfg.boos1_pos.x) || m_other_cfg.boos1_pos.x <= 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(data_element, "boos1_y", m_other_cfg.boos1_pos.y) || m_other_cfg.boos1_pos.y <= 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(data_element, "boss2_id", m_other_cfg.boss2_id) || m_other_cfg.boss2_id <= 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(data_element, "boos2_x", m_other_cfg.boos2_pos.x) || m_other_cfg.boos2_pos.x <= 0)
	{
		return -6;
	}

	if (!GetSubNodeValue(data_element, "boos2_y", m_other_cfg.boos2_pos.y) || m_other_cfg.boos2_pos.y <= 0)
	{
		return -7;
	}

	if (!GetSubNodeValue(data_element, "relive1_x", m_other_cfg.relive1_pos.x) || m_other_cfg.relive1_pos.x <= 0)
	{
		return -8;
	}

	if (!GetSubNodeValue(data_element, "relive1_y", m_other_cfg.relive1_pos.y) || m_other_cfg.relive1_pos.y <= 0)
	{
		return -9;
	}

	if (!GetSubNodeValue(data_element, "relive2_x", m_other_cfg.relive2_pos.x) || m_other_cfg.relive2_pos.x <= 0)
	{
		return -10;
	}

	if (!GetSubNodeValue(data_element, "relive2_y", m_other_cfg.relive2_pos.y) || m_other_cfg.relive2_pos.y <= 0)
	{
		return -11;
	}

	if (!GetSubNodeValue(data_element, "monster1_id", m_other_cfg.monster1_id) || !MONSTERPOOL->IsMonsterExist(m_other_cfg.monster1_id))
	{
		return -12;
	}

	if (!GetSubNodeValue(data_element, "monster2_id", m_other_cfg.monster2_id) || !MONSTERPOOL->IsMonsterExist(m_other_cfg.monster2_id))
	{
		return -13;
	}

	if (!GetSubNodeValue(data_element,"kill_monster1_zhangong", m_other_cfg.kill_monster1_zhangong) || m_other_cfg.kill_monster1_zhangong <= 0)
	{
		return -14;
	}

	if (!GetSubNodeValue(data_element, "kill_monster2_zhangong", m_other_cfg.kill_monster2_zhangong) || m_other_cfg.kill_monster2_zhangong <= 0)
	{
		return -15;
	}

// 	if (!GetSubNodeValue(data_element, "hurt_role_01_zhangong", m_other_cfg.hurt_role_01_zhangong) || m_other_cfg.hurt_role_01_zhangong <= 0)
// 	{
// 		return -16;
// 	}

	if (!GetSubNodeValue(data_element, "kill_role_zhangong", m_other_cfg.kill_role_zhangong) || m_other_cfg.kill_role_zhangong <= 0)
	{
		return -17;
	}

	if (!GetSubNodeValue(data_element, "hurt_boos_01_zhangong", m_other_cfg.hurt_boos_01_zhangong) || m_other_cfg.hurt_boos_01_zhangong <= 0)
	{
		return -18;
	}

	if (!GetSubNodeValue(data_element, "kill_boos_zhangong", m_other_cfg.kill_boos_zhangong) || m_other_cfg.kill_boos_zhangong <= 0)
	{
		return -19;
	}

	if (!GetSubNodeValue(data_element, "kill_boos_win_zhangong", m_other_cfg.kill_boos_win_zhangong) || m_other_cfg.kill_boos_win_zhangong <= 0)
	{
		return -20;
	}

	if (!GetSubNodeValue(data_element, "kill_boos_attack_zhangong", m_other_cfg.kill_boos_attack_zhangong) || m_other_cfg.kill_boos_attack_zhangong <= 0)
	{
		return -21;
	}

	if (!GetSubNodeValue(data_element, "online_will_get_zhangong", m_other_cfg.online_will_get_zhangong) || m_other_cfg.online_will_get_zhangong <= 0)
	{
		return -22;
	}

	if (!GetSubNodeValue(data_element, "how_much_time_will_get_zhangong", m_other_cfg.how_much_time_will_get_zhangong) || m_other_cfg.how_much_time_will_get_zhangong <= 0)
	{
		return -23;
	}	
	if (!GetSubNodeValue(data_element, "resource_x", m_other_cfg.resource_pos.x) || m_other_cfg.resource_pos.x <= 0)
	{
		return -24;
	}
	if (!GetSubNodeValue(data_element, "resource_y", m_other_cfg.resource_pos.y) || m_other_cfg.resource_pos.y <= 0)
	{
		return -25;
	}
	if (!GetSubNodeValue(data_element, "gong_qiang_x", m_other_cfg.gong_qiang_pos.x) || m_other_cfg.gong_qiang_pos.x <= 0)
	{
		return -26;
	}
	if (!GetSubNodeValue(data_element, "gong_qiang_y", m_other_cfg.gong_qiang_pos.y) || m_other_cfg.gong_qiang_pos.y <= 0)
	{
		return -27;
	}
	if (!GetSubNodeValue(data_element, "resource_zuo_xia_x", m_other_cfg.resource_zuo_xia_pos.x) || m_other_cfg.resource_zuo_xia_pos.x <= 0)
	{
		return -28;
	}
	if (!GetSubNodeValue(data_element, "resource_zuo_xia_y", m_other_cfg.resource_zuo_xia_pos.y) || m_other_cfg.resource_zuo_xia_pos.y <= 0)
	{
		return -29;
	}
	if (!GetSubNodeValue(data_element, "resource_you_shang_x", m_other_cfg.resource_you_shang_pos.x) || m_other_cfg.resource_you_shang_pos.x <= 0)
	{
		return -30;
	}
	if (!GetSubNodeValue(data_element, "resource_you_shang_y", m_other_cfg.resource_you_shang_pos.y) || m_other_cfg.resource_you_shang_pos.y <= 0)
	{
		return -31;
	}

	if (!GetSubNodeValue(data_element, "cz_fashion_yifu_id", m_other_cfg.cz_fashion_yifu_id) || m_other_cfg.cz_fashion_yifu_id <= 0 || NULL == ITEMPOOL->GetItem(m_other_cfg.cz_fashion_yifu_id))
	{
		return -32;
	}

	if (!GetSubNodeValue(data_element, "cz_fashion_equi_id", m_other_cfg.cz_fashion_equi_id) || m_other_cfg.cz_fashion_equi_id <= 0 || NULL == ITEMPOOL->GetItem(m_other_cfg.cz_fashion_equi_id))
	{
		return -33;
	}

	if (!GetSubNodeValue(data_element, "cz_lover_fashion_yifu_id", m_other_cfg.cz_lover_fashion_yifu_id) || m_other_cfg.cz_lover_fashion_yifu_id <= 0 || NULL == ITEMPOOL->GetItem(m_other_cfg.cz_lover_fashion_yifu_id))
	{
		return -133;
	}

	if (!GetSubNodeValue(data_element, "cz_lover_fashion_equi_id", m_other_cfg.cz_lover_fashion_equi_id) || m_other_cfg.cz_lover_fashion_equi_id <= 0 || NULL == ITEMPOOL->GetItem(m_other_cfg.cz_lover_fashion_equi_id))
	{
		return -134;
	}

	if (!GetSubNodeValue(data_element, "cz_gold_reward", m_other_cfg.cz_gold_reward) || m_other_cfg.cz_gold_reward <= 0)
	{
		return -34;
	}

	if (!GetSubNodeValue(data_element, "cz_shengwang_reward", m_other_cfg.cz_shengwang_reward) || m_other_cfg.cz_shengwang_reward <= 0)
	{
		return -35;
	}
	
	TiXmlElement *Itemelement = data_element->FirstChildElement("cz_reward_item");
	ItemID itemid = 0;
	if (NULL != Itemelement && GetSubNodeValue(Itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid) )
	{
		if (!m_other_cfg.cz_reward_item.ReadConfig(Itemelement))
		{
			return -51;
		}

	}else
	{
		return -52;
	}

	if (!GetSubNodeValue(data_element, "win_shengwang_reward", m_other_cfg.win_shengwang_reward) || m_other_cfg.win_shengwang_reward <= 0)
	{
		return -35;
	}

	Itemelement = data_element->FirstChildElement("win_reward_item");
	itemid = 0;
	if (NULL != Itemelement && GetSubNodeValue(Itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid) )
	{
		if (!m_other_cfg.win_reward_item.ReadConfig(Itemelement))
		{
			return -51;
		}
	}else
	{
		return -52;
	}

	if (!GetSubNodeValue(data_element, "fail_shengwang_reward", m_other_cfg.fail_shengwang_reward) || m_other_cfg.fail_shengwang_reward <= 0)
	{
		return -35;
	}

	Itemelement = data_element->FirstChildElement("fail_reward_item");
	itemid = 0;
	if (NULL != Itemelement && GetSubNodeValue(Itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid) )
	{
		if (!m_other_cfg.fail_reward_item.ReadConfig(Itemelement))
		{
			return -51;
		}
	}else
	{
		return -52;
	}

	{
		TiXmlElement *element = data_element->FirstChildElement("huizhang_extra_reward_list");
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

	if (!GetSubNodeValue(data_element, "lucky_interval", m_other_cfg.lucky_interval) || m_other_cfg.lucky_interval <= 0)
	{
		return -53;
	}
	
	{
		TiXmlElement *Itemelement = data_element->FirstChildElement("lucky_item");
		ItemID itemid = 0;
		if (NULL != Itemelement && GetSubNodeValue(Itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid) )
		{
			if (!m_other_cfg.lucky_item.ReadConfig(Itemelement))
			{
				return -54;
			}

		}else
		{
			return -55;
		}
	}

	if (!GetSubNodeValue(data_element, "luck_people", m_other_cfg.luck_people_num) || m_other_cfg.luck_people_num <= 0)
	{
		return -56;
	}

	if (!GetSubNodeValue(data_element, "opengame_day", m_other_cfg.opengame_day) || m_other_cfg.opengame_day <= 0)
	{
		return -57;
	}

	if (!GetSubNodeValue(data_element, "worship_scene_id", m_other_cfg.worship_scene_id) || !SceneRegister::Instance().CheckSceneIsExist(m_other_cfg.worship_scene_id))
	{
		return -58;
	}

	if (!GetSubNodeValue(data_element, "worship_pos_x", m_other_cfg.worship_pos.x) || m_other_cfg.worship_pos.x <= 0)
	{
		return -59;
	}

	if (!GetSubNodeValue(data_element, "worship_pos_y", m_other_cfg.worship_pos.y) || m_other_cfg.worship_pos.y <= 0)
	{
		return -60;
	}

	//if (!GetSubNodeValue(data_element, "worship_duration", m_other_cfg.worship_duration) || m_other_cfg.worship_duration <= 0)
	//{
	//	return -61;
	//}

	//if (!GetSubNodeValue(data_element, "worship_start_time_s", m_other_cfg.worship_start_time_s) || m_other_cfg.worship_start_time_s <= 0)
	//{
	//	return -62;
	//}

	if (!GetSubNodeValue(data_element, "worship_range", m_other_cfg.worship_range) || m_other_cfg.worship_range <= 0)
	{
		return -63;
	}

	if (!GetSubNodeValue(data_element, "worship_addexp_interval", m_other_cfg.worship_addexp_interval) || m_other_cfg.worship_addexp_interval <= 0)
	{
		return -64;
	}

	if (!GetSubNodeValue(data_element, "worship_click_time", m_other_cfg.worship_click_time_limit) || m_other_cfg.worship_click_time_limit <= 0)
	{
		return -65;
	}

	if (!GetSubNodeValue(data_element, "worship_click_cd", m_other_cfg.worship_click_cd) || m_other_cfg.worship_click_cd <= 0)
	{
		return -66;
	}

	if (!GetSubNodeValue(data_element, "lucky_interval", m_other_cfg.lucky_interval) || m_other_cfg.lucky_interval <= 0)
	{
		return -67;
	}

	if (!GetSubNodeValue(data_element, "cz_wife_title_id", m_other_cfg.cz_wife_title_id) || m_other_cfg.cz_wife_title_id <= 0)
	{
		return -68;
	}

	if (!GetSubNodeValue(data_element, "cz_husband_title_id", m_other_cfg.cz_husband_title_id) || m_other_cfg.cz_husband_title_id <= 0)
	{
		return -69;
	}

	if (!GetSubNodeValue(data_element, "cz_guild_member_title_id", m_other_cfg.cz_guild_member_title_id) || m_other_cfg.cz_guild_member_title_id <= 0)
	{
		return -70;
	}

	return 0;
}

int GongChengZhanConfig::InitDailyReward(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	while (NULL != data_element)
	{
		GczDailyRewardItemCfg item_cfg;

		if (!GetSubNodeValue(data_element, "reward_type", item_cfg.reward_type) || item_cfg.reward_type < 0 || item_cfg.reward_type >= GczDailyRewardItemCfg::REWARD_TYPE_MAX)
		{
			return -1;
		}

		TiXmlElement *item_element_list = data_element->FirstChildElement("reward_item_list");
		if (NULL == item_element_list)
		{
			return -2;
		}

		TiXmlElement *reward_item_element = item_element_list->FirstChildElement("reward_item");
		if (NULL == reward_item_element)
		{
			return -3;
		}

		int reward_count = 0;

		while (NULL != reward_item_element)
		{
			if (reward_count >= MAX_ATTACHMENT_ITEM_NUM)
			{
				return -4;
			}
			int item_id = 0;
			if (NULL != reward_item_element && GetSubNodeValue(reward_item_element, "item_id", item_id) && NULL != ITEMPOOL->GetItem(item_id))
			{
				if (!item_cfg.reward_item_list[reward_count].ReadConfig(reward_item_element))
				{
					return -5;
				}
			}else
			{
				return -6;
			}

			++ reward_count;
			reward_item_element = reward_item_element->NextSiblingElement();
		}

		m_daily_reward_vec.push_back(item_cfg);

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int GongChengZhanConfig::InitWorshipCfg(TiXmlElement* RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int last_level = -1;

	while (NULL != data_element)
	{
		GongChengZhanWorshipExpConfig cfg;
		if (!GetSubNodeValue(data_element, "role_level", cfg.level) || cfg.level <= 0 || last_level >= cfg.level)
		{
			return -1;
		}

		last_level = cfg.level;

		if (!GetSubNodeValue(data_element, "interval_addexp", cfg.interval_addexp) || cfg.interval_addexp <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "click_addexp", cfg.click_addexp) || cfg.click_addexp <= 0)
		{
			return -3;
		}

		m_worship_exp_cfg_vec.push_back(cfg);

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int GongChengZhanConfig::InitSosCfg(TiXmlElement *RootElemen)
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

// 玩家进入场景时对应的pos
int GongChengZhanConfig::GetEnterPos(bool is_shou_site, Posi *enter_pos)
{
	if (NULL == enter_pos) return 0;

	if (is_shou_site)
	{
		*enter_pos = m_other_cfg.relive2_pos;
	}
	else
	{
		*enter_pos = m_other_cfg.relive1_pos;
	}

	return m_other_cfg.scene_id;
}

// 根据战功获取对应的奖励
GczZhangongRewardItemCfg *GongChengZhanConfig::GetGczZhangongRewardItemCfgForZhangong(int zhangong)
{
	if (!m_zhangong_reward_vec.empty())
	{
		// 没有奖励
		if(zhangong < m_zhangong_reward_vec[0].zhangong)
		{
			return NULL;
		}
		
		// 最大的奖励
		if(zhangong >= m_zhangong_reward_vec[m_zhangong_reward_vec.size() - 1].zhangong)
		{
			return &m_zhangong_reward_vec[m_zhangong_reward_vec.size() - 1];
		}

		int size = static_cast<int>(m_zhangong_reward_vec.size());
		for (int i = 0; i < size; ++ i)
		{
			if(i + 1 >= size)
			{
				return NULL;
			}

			if(zhangong >= m_zhangong_reward_vec[i].zhangong && zhangong < m_zhangong_reward_vec[i + 1].zhangong)
			{
				return &m_zhangong_reward_vec[i];
			}
		}
	}
	return NULL;
}

bool GongChengZhanConfig::GetChengZhuShizhuang(int *yf_part_type, int *yf_part_index, int *wq_part_type, int *wq_part_index, bool is_lover)
{
	if (NULL == yf_part_type || NULL == yf_part_index || NULL == wq_part_type || NULL == wq_part_index)
	{
		return false;
	}

	const ItemBase *yf_card = nullptr;
	const ItemBase *wq_card = nullptr;
	if (is_lover)
	{
		yf_card = ITEMPOOL->GetItem(m_other_cfg.cz_lover_fashion_yifu_id);
		wq_card = ITEMPOOL->GetItem(m_other_cfg.cz_lover_fashion_equi_id);
	}
	else
	{
		yf_card = ITEMPOOL->GetItem(m_other_cfg.cz_fashion_yifu_id);
		wq_card = ITEMPOOL->GetItem(m_other_cfg.cz_fashion_equi_id);
	}

	if (NULL == yf_card || NULL == wq_card || ItemBase::I_TYPE_EXPENSE != yf_card->GetItemType() || ItemBase::I_TYPE_EXPENSE != wq_card->GetItemType())
	{
		return false;
	}

	NorexItem *yf_norexitem = (NorexItem *)yf_card;
	NorexItem *wq_norexitem = (NorexItem *)wq_card;

	*yf_part_type = yf_norexitem->GetParam1();
	*yf_part_index = yf_norexitem->GetParam2();
	*wq_part_type = wq_norexitem->GetParam1();
	*wq_part_index = wq_norexitem->GetParam2();

	return true;
}

const GongChengZhanWorshipExpConfig * GongChengZhanConfig::GetWorshipExpCfg(const int role_level)
{
	for (auto it = m_worship_exp_cfg_vec.begin(); it != m_worship_exp_cfg_vec.end(); ++it)
	{
		if (role_level <= it->level)
		{
			return &(*it);
		}
	}

	return nullptr;
}

const GczDailyRewardItemCfg *GongChengZhanConfig::GetDailyRewardItemCfg(int reward_type)
{
	if (reward_type < 0 || reward_type >= static_cast<int>(m_daily_reward_vec.size()))
	{
		return NULL;
	}

	return &m_daily_reward_vec[reward_type];
}

int GongChengZhanConfig::GetSosCost(int times)
{
	if (times < 0 || times >= static_cast<int>(m_sos_cost_cfg_vec.size()))
	{
		return -1;
	}

	return m_sos_cost_cfg_vec[times];
}