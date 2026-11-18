#include "territorywarconfig.hpp"
#include "monster/monsterpool.h"
#include "item/itempool.h"
#include "servercommon/configcommon.h"
#include "global/rank/rankmanager.hpp"
#include "servercommon/errornum.h"
#include "global/guild/guildmanager.hpp"
#include "global/guild/guild.hpp"
#include "checkresourcecenter.hpp"
#include "obj/character/role.h"

TerritoryWarConfig::TerritoryWarConfig()
{
}

TerritoryWarConfig::~TerritoryWarConfig()
{
}

bool TerritoryWarConfig::Init(const std::string &configname, std::string *err)
{
	char err_info[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if ("" == configname || !document.LoadFile(configname))
	{
		sprintf(err_info,"%s load TerritoryWarConfig fail !\n %s",configname.c_str(),document.ErrorDesc());
		*err = err_info;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = configname + " xml root node error";
		return false;
	}

	{	// ÆäËûÅäÖÃ
		TiXmlElement *root_elment = RootElement->FirstChildElement("other");
		if (NULL == root_elment)
		{
			*err = configname + "xml not other node";
			return false;
		}
		iRet = this->InitOtherCfg(root_elment);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitOtherCfg fail %d ", configname.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{	// ½¨ÖþÅäÖÃ
		TiXmlElement *root_elment = RootElement->FirstChildElement("building");
		if (NULL == root_elment)
		{
			*err = configname + "xml not building node";
			return false;
		}
		iRet = this->InitbBuildingCfg(root_elment);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitbBuildingCfg fail %d ", configname.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{	// Õ½¶·ÉÌµêÅäÖÃ
		TiXmlElement *root_elment = RootElement->FirstChildElement("fight_shop");
		if (NULL == root_elment)
		{
			*err = configname + "xml not fight_shop node";
			return false;
		}
		iRet = this->InitFightShopCfg(root_elment);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitFightShopCfg fail %d ", configname.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{	// ¸´»îÉÌµêÅäÖÃ
		TiXmlElement *root_elment = RootElement->FirstChildElement("relive_shop");
		if (NULL == root_elment)
		{
			*err = configname + "xml not relive_shop node";
			return false;
		}
		iRet = this->InitReliveShopCfg(root_elment);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitReliveShopCfg fail %d ", configname.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{	// ¼¼ÄÜÅäÖÃ
		TiXmlElement *root_elment = RootElement->FirstChildElement("skill_list");
		if (NULL == root_elment)
		{
			*err = configname + "xml not skill_list node";
			return false;
		}
		iRet = this->InitSkill(root_elment);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitSkill fail %d ", configname.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{	// ¸öÈË»ý·Ö½±ÀøÅäÖÃ
		TiXmlElement *root_elment = RootElement->FirstChildElement("personal_credit_reward");
		if (NULL == root_elment)
		{
			*err = configname + "xml not personal_credit_reward node";
			return false;
		}
		iRet = this->InitPersonaleRewardCfg(root_elment);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitPersonaleRewardCfg fail %d ", configname.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{	// ¹Ò»ú¹ÖÎïÅäÖÃ
		TiXmlElement *root_elment = RootElement->FirstChildElement("guaji_monster");
		if (NULL == root_elment)
		{
			*err = configname + "xml not guaji_monster node";
			return false;
		}
		iRet = this->InitGuajiMonster(root_elment);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitGuajiMonster fail %d ", configname.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{	// »î¶¯½áÊø½±ÀøÅäÖÃ
		TiXmlElement *root_elment = RootElement->FirstChildElement("activity_close_reward");
		if (NULL == root_elment)
		{
			*err = configname + "xml not activity_close_reward node";
			return false;
		}
		iRet = this->InitActivityEndCfg(root_elment);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitActivityEndCfg fail %d ", configname.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{	// ¹Ì¶¨ÉËº¦ÅäÖÃ
		TiXmlElement *root_elment = RootElement->FirstChildElement("player_fix_hurt");
		if (NULL == root_elment)
		{
			*err = configname + "xml not player_fix_hurt node";
			return false;
		}
		iRet = this->InitFixHurtCfg(root_elment);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitFixHurtCfg fail %d ", configname.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

int TerritoryWarConfig::InitOtherCfg(TiXmlElement *RootElement)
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

	if (!GetSubNodeValue(dataElement,"blue_relive_pos_x",m_other_cfg.blue_relive_pos.x) || m_other_cfg.blue_relive_pos.x <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement,"blue_relive_pos_y",m_other_cfg.blue_relive_pos.y) || m_other_cfg.blue_relive_pos.y <= 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement,"red_relive_pos_x",m_other_cfg.red_relive_pos.x) || m_other_cfg.red_relive_pos.x <= 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElement,"red_relive_pos_y",m_other_cfg.red_relive_pos.y) || m_other_cfg.red_relive_pos.y <= 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(dataElement,"kill_player_credit",m_other_cfg.kill_player_credit) || m_other_cfg.kill_player_credit < 0)
	{
		return -6;
	}

	if (!GetSubNodeValue(dataElement,"kill_car_credit",m_other_cfg.kill_car_credit) || m_other_cfg.kill_car_credit < 0)
	{
		return -7;
	}

	if(!GetSubNodeValue(dataElement,"add_credit_interval_s",m_other_cfg.add_credit_interval_s) || m_other_cfg.add_credit_interval_s <= 0)
	{
		return -8;
	}

	if(!GetSubNodeValue(dataElement,"add_credit",m_other_cfg.add_credit) || m_other_cfg.add_credit < 0)
	{
		return -9;
	}

	if(!GetSubNodeValue(dataElement,"kill_player_guild_credit",m_other_cfg.kill_player_guild_credit) || m_other_cfg.kill_player_guild_credit < 0)
	{
		return -8;
	}

	if(!GetSubNodeValue(dataElement,"kill_car_guild_credit",m_other_cfg.kill_car_guild_credit) || m_other_cfg.kill_car_guild_credit < 0)
	{
		return -9;
	}

	if(!GetSubNodeValue(dataElement,"kill_player_assist_credit",m_other_cfg.kill_player_assist_credit) || m_other_cfg.kill_player_assist_credit < 0)
	{
		return -10;
	}

	if(!GetSubNodeValue(dataElement,"kill_car_assist_credit",m_other_cfg.kill_car_assist_credit) || m_other_cfg.kill_car_assist_credit < 0)
	{
		return -11;
	}

	if(!GetSubNodeValue(dataElement,"assist_vaild_time",m_other_cfg.assist_vaild_time) || m_other_cfg.assist_vaild_time < 0)
	{
		return -12;
	}

	if(!GetSubNodeValue(dataElement,"ice_landmine_num_limit",m_other_cfg.ice_landmine_num_limit) || m_other_cfg.ice_landmine_num_limit < 0)
	{
		return -13;
	}

	if(!GetSubNodeValue(dataElement,"fire_landmine_num_limit",m_other_cfg.fire_landmine_num_limit) || m_other_cfg.fire_landmine_num_limit < 0)
	{
		return -14;
	}

	if(!GetSubNodeValue(dataElement,"center_relive_point_id",m_other_cfg.center_relive_point_id) || m_other_cfg.center_relive_point_id < 0 || !MONSTERPOOL->IsMonsterExist(m_other_cfg.center_relive_point_id))
	{
		return -15;
	}

	if(!GetSubNodeValue(dataElement,"red_fortress_id",m_other_cfg.red_fortress_id) || m_other_cfg.red_fortress_id < 0 || !MONSTERPOOL->IsMonsterExist(m_other_cfg.red_fortress_id))
	{
		return -16;
	}

	if(!GetSubNodeValue(dataElement,"blue_fortress_id",m_other_cfg.blue_fortress_id) || m_other_cfg.blue_fortress_id < 0 || !MONSTERPOOL->IsMonsterExist(m_other_cfg.blue_fortress_id))
	{
		return -17;
	}

	if(!GetSubNodeValue(dataElement,"attack_notice_interval",m_other_cfg.attack_notice_interval) || m_other_cfg.attack_notice_interval < 0 )
	{
		return -18;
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
		return -19;
	}

	{
		TiXmlElement *Itemelement = dataElement->FirstChildElement("lucky_item");
		ItemID itemid = 0;
		if (NULL != Itemelement && GetSubNodeValue(Itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid))
		{
			if (!m_other_cfg.lucky_item.ReadConfig(Itemelement))
			{
				return -20;
			}

		}else
		{
			return -21;
		}
	}

	if (!GetSubNodeValue(dataElement, "luck_people", m_other_cfg.luck_people_num) || m_other_cfg.luck_people_num <= 0)
	{
		return -22;
	}

	return 0; 
}

int TerritoryWarConfig::InitbBuildingCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while(NULL != dataElement)
	{
		int building_id = 0;
		if (!GetSubNodeValue(dataElement,"building_id",building_id) || building_id <= 0)
		{
			return -1;
		}

		std::map<int, TerritroyWarBuildingCfg>::iterator it = m_building_cfg_list.find(building_id);
		if (m_building_cfg_list.end() != it)
		{
			return -2;
		}

		TerritroyWarBuildingCfg cfg;
		cfg.building_id = building_id;

		if (!GetSubNodeValue(dataElement,"building_pos_x",cfg.building_pos.x) || cfg.building_pos.x <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement,"building_pos_y",cfg.building_pos.y) || cfg.building_pos.y <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement,"guild_credit_reward",cfg.guild_credit_reward) || cfg.guild_credit_reward <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement,"personal_credit_reward",cfg.personal_credit_reward) || cfg.personal_credit_reward <= 0)
		{
			return -6;
		}


		if (!GetSubNodeValue(dataElement,"side",cfg.side) || cfg.side < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement,"preposition_monster_1",cfg.preposition_monster_1) || cfg.preposition_monster_1 < 0)
		{
			return -8;
		}

		if (0 != cfg.preposition_monster_1)
		{
			std::map<int, TerritroyWarBuildingCfg>::iterator monster_1 = m_building_cfg_list.find(cfg.preposition_monster_1);
			if (m_building_cfg_list.end() == monster_1)
			{
				return -9;
			}
		}

		if (!GetSubNodeValue(dataElement,"preposition_monster_2",cfg.preposition_monster_2) || cfg.preposition_monster_2 < 0)
		{
			return -10;
		}

		if (0 != cfg.preposition_monster_2)
		{
			std::map<int, TerritroyWarBuildingCfg>::iterator monster_2 = m_building_cfg_list.find(cfg.preposition_monster_2);
			if (m_building_cfg_list.end() == monster_2)
			{
				return -11;
			}
		}

		if(!GetSubNodeValue(dataElement,"building_index",cfg.building_index) || cfg.building_index < 0)
		{
			return -12;
		}

		if(!GetSubNodeValue(dataElement,"assist_credit_reward", cfg.kill_assist_credit) || cfg.kill_assist_credit < 0)
		{
			return -13;
		}

		if(!GetSubNodeValue(dataElement,"assist_vaild_time", cfg.assist_vaild_time) || cfg.assist_vaild_time < 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(dataElement,"tower_attack_man_per", cfg.tower_attack_man_per) || cfg.tower_attack_man_per < 0 || cfg.tower_attack_man_per > 10000)
		{
			return -15;
		}

		if (!GetSubNodeValue(dataElement,"tower_attack_fight_car_per", cfg.tower_attack_fight_car_per) || cfg.tower_attack_fight_car_per < 0 || cfg.tower_attack_fight_car_per > 10000)
		{
			return -16;
		}

		if (!GetSubNodeValue(dataElement,"tower_attack_fang_car_per", cfg.tower_attack_fang_car_per) || cfg.tower_attack_fang_car_per < 0 || cfg.tower_attack_fang_car_per > 10000)
		{
			return -17;
		}

		if (!GetSubNodeValue(dataElement,"tower_attack_cure_car_per", cfg.tower_attack_cure_car_per) || cfg.tower_attack_cure_car_per < 0 || cfg.tower_attack_cure_car_per > 10000)
		{
			return -18;
		}

		m_building_cfg_list[building_id] = cfg;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int TerritoryWarConfig::InitFightShopCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while(NULL != dataElement)
	{
		int type = 0;
		if (!GetSubNodeValue(dataElement, "type", type) || type < 0)
		{ 
			return -1;
		}
		
		int goods_id = 0;
		if (!GetSubNodeValue(dataElement, "goods_id", goods_id) || goods_id < 0 || m_fight_shop_cfg_list[type].end() != m_fight_shop_cfg_list[type].find(goods_id))
		{ 
			return -2;
		}
		TerritroyWarFightShopCfg &cfg = m_fight_shop_cfg_list[type][goods_id];
		cfg.type = type;
		cfg.goods_id = goods_id;
	

		if (!GetSubNodeValue(dataElement, "cost_credit", cfg.cost_credit) || cfg.cost_credit <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement,"guild_credit_reward", cfg.guild_credit_reward) || cfg.guild_credit_reward < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement,"personal_credit_reward", cfg.personal_credit_reward) || cfg.personal_credit_reward < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement,"param1", cfg.param1) || cfg.param1 < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement,"param2", cfg.param2) || cfg.param2 < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement,"param3", cfg.param3) || cfg.param3 < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement,"param4", cfg.param4) || cfg.param4 < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement,"param5", cfg.param5) || cfg.param5 < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement,"param6", cfg.param6) || cfg.param6 < 0)
		{
			return -10;
		}

		dataElement = dataElement->NextSiblingElement();
	}
	
	return 0;
}

int TerritoryWarConfig::InitReliveShopCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_goods_id = -1;

	while(NULL != dataElement)
	{
		int goods_id = 0;
		if (!GetSubNodeValue(dataElement, "goods_id", goods_id) || goods_id < 0 || goods_id <= last_goods_id)
		{ 
			return -1;
		}

		TerritroyWarReliveShopCfg &cfg = m_relive_shop_cfg_list[goods_id];
		cfg.goods_id = goods_id;
		last_goods_id = goods_id;

		if (!GetSubNodeValue(dataElement,"cost_credit", cfg.cost_credit) || cfg.cost_credit <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement,"param1", cfg.param1) || cfg.param1 < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement,"param2", cfg.param2) || cfg.param2 < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement,"param3", cfg.param3) || cfg.param3 < 0)
		{
			return -5;
		}

		dataElement = dataElement->NextSiblingElement();
	}
	return 0;
}

int TerritoryWarConfig::InitSkill(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int last_skill_index = 0;
	while (NULL != data_element)
	{
		int skill_index = 0;
		if (!GetSubNodeValue(data_element, "skill_index", skill_index) || (1 != skill_index - last_skill_index) || TW_SKILL_INVALID >= skill_index || TW_SKILL_MAX <= skill_index)
		{
			return -1;
		}
		last_skill_index = skill_index;

		TerritroyWarSkillItemCfg &item_cfg = m_skill_map[skill_index];
		item_cfg.skill_index = skill_index;

		if (!GetSubNodeValue(data_element, "skill_level", item_cfg.skill_level) || item_cfg.skill_level <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "distance", item_cfg.distance) || item_cfg.distance <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "attack_range", item_cfg.attack_range) || item_cfg.attack_range <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "enemy_num", item_cfg.enemy_num) || item_cfg.enemy_num <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "cd_s", item_cfg.cd_s) || item_cfg.cd_s <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "hurt_percent", item_cfg.hurt_percent) || item_cfg.hurt_percent < 0 || item_cfg.hurt_percent > 10000)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "fix_hurt", item_cfg.fix_hurt) || item_cfg.fix_hurt < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "param_a", item_cfg.param_a) || item_cfg.param_a < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(data_element, "param_b", item_cfg.param_b) || item_cfg.param_b < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(data_element, "param_c", item_cfg.param_c) || item_cfg.param_c < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(data_element, "param_d", item_cfg.param_d) || item_cfg.param_d < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(data_element, "fix_hurt_on_fight_car", item_cfg.fix_hurt_on_fight_car) || item_cfg.fix_hurt_on_fight_car < 0 || item_cfg.fix_hurt_on_fight_car > 10000)
		{
			return -13;
		}

		if (!GetSubNodeValue(data_element, "fix_hurt_on_fang_car", item_cfg.fix_hurt_on_fang_car) || item_cfg.fix_hurt_on_fang_car < 0 || item_cfg.fix_hurt_on_fang_car > 10000)
		{
			return -14;
		}

		if (!GetSubNodeValue(data_element, "fix_hurt_on_cure_car", item_cfg.fix_hurt_on_cure_car) || item_cfg.fix_hurt_on_cure_car < 0 || item_cfg.fix_hurt_on_cure_car > 10000)
		{
			return -15;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int TerritoryWarConfig::InitPersonaleRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_person_credit_min = 0;
	int last_index = 0;

	while(NULL != dataElement)
	{
		int person_credit_min = 0;
		if (!GetSubNodeValue(dataElement, "person_credit_min", person_credit_min) || person_credit_min < 0 || person_credit_min <= last_person_credit_min)
		{ 
			return -1;
		}

		TerritroyWarPersonalRewardCfg &cfg = m_person_credit_reward_cfg_list[person_credit_min];
		cfg.person_credit_min = person_credit_min;
		last_person_credit_min = person_credit_min;

		if (!GetSubNodeValue(dataElement,"person_credit_max", cfg.person_credit_max) || cfg.person_credit_max <= 0 || cfg.person_credit_min > cfg.person_credit_max)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement,"reward_index", cfg.reward_index) || cfg.reward_index <= 0 || cfg.reward_index > 31 || cfg.reward_index < last_index)
		{
			return -3;
		}

		last_index = cfg.reward_index;

		TiXmlElement *Itemelement = dataElement->FirstChildElement("item1");
		ItemID itemid = 0;
		if (NULL != Itemelement && GetSubNodeValue(Itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid))
		{
			if (!cfg.item_1.ReadConfig(Itemelement))
			{
				return -4;
			}
		}

		Itemelement = dataElement->FirstChildElement("item2");
		itemid = 0;
		if (NULL != Itemelement && GetSubNodeValue(Itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid))
		{
			if (!cfg.item_2.ReadConfig(Itemelement))
			{
				return -5;
			}
		}

		Itemelement = dataElement->FirstChildElement("item3");
		itemid = 0;
		if (NULL != Itemelement && GetSubNodeValue(Itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid))
		{
			if (!cfg.item_3.ReadConfig(Itemelement))
			{
				return -6;
			}
		}

		if (!GetSubNodeValue(dataElement,"banggong", cfg.banggong) || cfg.banggong < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement,"shengwang", cfg.shengwang) || cfg.shengwang < 0)
		{
			return -8;
		}

		dataElement = dataElement->NextSiblingElement();
	}
	return 0;
}

int TerritoryWarConfig::InitGuajiMonster(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_monster_id = 0;

	while(NULL != dataElement)
	{
		int monster_id = 0;
		if (!GetSubNodeValue(dataElement, "monster_id", monster_id) || monster_id <= 0 || monster_id <= last_monster_id)
		{ 
			return -1;
		}

		TerritroyWarGuajiMonsterCfg &cfg = m_guaji_monster_cfg_list[monster_id];
		cfg.monster_id = monster_id;
		last_monster_id = monster_id;

		if (!GetSubNodeValue(dataElement,"kill_credit_reward", cfg.kill_credit_reward) || cfg.kill_credit_reward < 0)
		{
			return -2;
		}

		dataElement = dataElement->NextSiblingElement();
	}
	return 0;
}

int TerritoryWarConfig::InitActivityEndCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while(NULL != dataElement)
	{
		int room_index = 0;
		if (!GetSubNodeValue(dataElement, "room_index", room_index) || room_index < 0 || room_index >= MAX_TRRITORYWAR_ROOM)
		{ 
			return -1;
		}

		int reward_index = 0;
		if (!GetSubNodeValue(dataElement, "reward_index", reward_index) || reward_index < 0 || m_activity_reward_cfg_list[room_index].end() != m_activity_reward_cfg_list[room_index].find(reward_index))
		{ 
			return -2;
		}
		TerritroyWarActivityEndCfg &cfg = m_activity_reward_cfg_list[room_index][reward_index];
		cfg.room_index = room_index;
		cfg.reward_index = reward_index;

		TiXmlElement *Itemelement = dataElement->FirstChildElement("item1");
		ItemID itemid = 0;
		if (NULL != Itemelement && GetSubNodeValue(Itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid))
		{
			if (!cfg.reward_item_1.ReadConfig(Itemelement))
			{
				return -3;
			}
		}

		Itemelement = dataElement->FirstChildElement("item2");
		itemid = 0;
		if (NULL != Itemelement && GetSubNodeValue(Itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid))
		{
			if (!cfg.reward_item_2.ReadConfig(Itemelement))
			{
				return -4;
			}
		}

		Itemelement = dataElement->FirstChildElement("item3");
		itemid = 0;
		if (NULL != Itemelement && GetSubNodeValue(Itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid))
		{
			if (!cfg.reward_item_3.ReadConfig(Itemelement))
			{
				return -5;
			}
		}

		if (!GetSubNodeValue(dataElement, "banggong", cfg.banggong) || cfg.banggong < 0)
		{ 
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "shengwang", cfg.shengwang) || cfg.shengwang < 0)
		{ 
			return -7;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int TerritoryWarConfig::InitFixHurtCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	if(!GetSubNodeValue(dataElement,"man_attack_fight_car_per", m_fixhurt_cfg.man_attack_fight_car_per) || m_fixhurt_cfg.man_attack_fight_car_per < 0 || m_fixhurt_cfg.man_attack_fight_car_per > 10000)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement,"fix_hurt_on_tower", m_fixhurt_cfg.fix_hurt_on_tower) || m_fixhurt_cfg.fix_hurt_on_tower < 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement,"fix_hurt_on_relive", m_fixhurt_cfg.fix_hurt_on_relive) || m_fixhurt_cfg.fix_hurt_on_relive < 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement,"fix_hurt_on_fortress", m_fixhurt_cfg.fix_hurt_on_fortress) || m_fixhurt_cfg.fix_hurt_on_fortress < 0)
	{
		return -4;
	}

	if(!GetSubNodeValue(dataElement,"man_attack_fang_car_per", m_fixhurt_cfg.man_attack_fang_car_per) || m_fixhurt_cfg.man_attack_fang_car_per < 0 || m_fixhurt_cfg.man_attack_fang_car_per > 10000)
	{
		return -9;
	}

	if(!GetSubNodeValue(dataElement,"man_attack_cure_car_per", m_fixhurt_cfg.man_attack_cure_car_per) || m_fixhurt_cfg.man_attack_cure_car_per < 0 || m_fixhurt_cfg.man_attack_cure_car_per > 10000)
	{
		return -10;
	}

	return 0; 
}

int TerritoryWarConfig::GetTerritoryWarEnterInfo(Role *role,Posi *pos)
{
	if (NULL == pos || NULL == role) return 0;

	if (INVALID_GUILD_ID == role->GetGuildID())
	{
		role->NoticeNum(errornum::EN_ENTER_NOT_GUILD);
		return 0;
	}

	Guild *guild = GuildManager::Instance().GetGuild(role->GetUserId());
	if (NULL == guild)
	{
		return 0;
	}
	
	int rank = guild->GetGuildBattleRank();

	if (rank <= 0 || rank > Protocol::CAN_JOIN_MAX_RANK)
	{
		role->NoticeNum(errornum::EN_ENTER_GUILD_NOT_HAV_QUALIFICATION);
		return 0;
	}
	else
	{
		long long side = rank % 2;
		if(side)
		{
			*pos = m_other_cfg.red_relive_pos;
		}
		else
		{
			*pos = m_other_cfg.blue_relive_pos;
		}
	}

	return m_other_cfg.scene_id;
}

GuildID TerritoryWarConfig::GetGuildIDByRank(int rank)
{
	if (rank <= 0 || rank > 10)
	{
		return INVALID_GUILD_ID;
	}
	else
	{
		GuildID guildbattel_rank_list[Protocol::CAN_JOIN_MAX_RANK];
		memset(guildbattel_rank_list, 0, sizeof(guildbattel_rank_list));
		GuildRank *guild_rank = RankManager::Instance().GetGuildRank();
		if (NULL != guild_rank)
		{
			guild_rank->GetRankTopGuild(GUILD_RANK_TYPE_GUILDBATTLE, Protocol::CAN_JOIN_MAX_RANK, guildbattel_rank_list);
			return guildbattel_rank_list[rank - 1];
		}
	}

	return INVALID_GUILD_ID;
}

bool TerritoryWarConfig::CanEnterRoom(Role *role, int room_index)
{
	if (NULL == role)
	{
		return false;
	}

	if (INVALID_GUILD_ID == role->GetGuildID())
	{
		role->NoticeNum(errornum::EN_ENTER_NOT_GUILD);
		return false;
	}

	Guild *guild = GuildManager::Instance().GetGuild(role->GetUserId());
	if (NULL == guild)
	{
		role->NoticeNum(errornum::EN_ENTER_NOT_GUILD);
		return false;
	}

	int rank = guild->GetGuildBattleRank();

	if (rank < 1 || rank > Protocol::CAN_JOIN_MAX_RANK)
	{
		role->NoticeNum(errornum::EN_ENTER_GUILD_NOT_HAV_QUALIFICATION);
		return false;
	}
	
	if (0 == room_index)
	{
		if (rank == 1 || rank == 2)
			return true;
	}
	else if (1 == room_index)
	{
		if (rank == 3 || rank == 4)
			return true;
	}
	else if (2 == room_index)
	{
		if (rank == 5 || rank == 6)
			return true;
	}
	else if (3 == room_index)
	{
		if (rank == 7 || rank == 8)
			return true;
	}
	else if (4 == room_index)
	{
		if (rank == 9 || rank == 10)
			return true;
	}

	return false;
}

const TerritroyWarBuildingCfg * TerritoryWarConfig::GetBuildingCfg(int building_id) const
{
	if (building_id <= 0)
	{
		return NULL;
	}

	const std::map<int,TerritroyWarBuildingCfg>::const_iterator iter = m_building_cfg_list.find(building_id);

	if (m_building_cfg_list.end() != iter) 
	{
		return &iter->second;
	}

	return NULL;
}

const TerritroyWarFightShopCfg * TerritoryWarConfig::GetFightShopCfg(short type,short goods_id) const
{
	if (type < 0 || goods_id < 0)
	{
		return NULL;
	}

	const std::map<short, TerritroyWarFightShopCfg>::const_iterator iter = m_fight_shop_cfg_list[type].find(goods_id);

	if (m_fight_shop_cfg_list[type].end() != iter) 
	{
		return &iter->second;
	}

	return NULL;
}

const TerritroyWarReliveShopCfg * TerritoryWarConfig::GetReliveShopCfg(short goods_id) const
{
	if (goods_id < 0)
	{
		return NULL;
	}

	const std::map<short, TerritroyWarReliveShopCfg>::const_iterator iter = m_relive_shop_cfg_list.find(goods_id);

	if (m_relive_shop_cfg_list.end() != iter) 
	{
		return &iter->second;
	}

	return NULL;
}

const TerritroyWarSkillItemCfg * TerritoryWarConfig::GetSkillItemCfg(int skill_index) const
{
	std::map<int,  TerritroyWarSkillItemCfg>::const_iterator iter = m_skill_map.find(skill_index);
	if (m_skill_map.end() == iter)
	{
		return NULL;
	}

	return &iter->second;
}

const TerritroyWarPersonalRewardCfg * TerritoryWarConfig::GetPersonalCreditCfg(int credit)const
{
	if (credit <= 0) return NULL;

	std::map<int,TerritroyWarPersonalRewardCfg>::const_iterator iter = m_person_credit_reward_cfg_list.begin();

	for (;iter != m_person_credit_reward_cfg_list.end();iter++)
	{
		if (iter->second.person_credit_min <= credit && credit <= iter->second.person_credit_max)
		{
			return &iter->second;
		}
	}

	return NULL;
}

const TerritroyWarPersonalRewardCfg * TerritoryWarConfig::GetPersonalCreditCfgByIndex(int index)const
{
	if (index <= 0) return NULL;

	std::map<int,TerritroyWarPersonalRewardCfg>::const_iterator iter = m_person_credit_reward_cfg_list.begin();

	for (;iter != m_person_credit_reward_cfg_list.end();iter++)
	{
		if (iter->second.reward_index == index)
		{
			return &iter->second;
		}
	}

	return NULL;
}

const TerritroyWarGuajiMonsterCfg* TerritoryWarConfig::GetGuajiMonsterCfg(int monster_id) const
{
	if (monster_id < 0)
	{
		return NULL;
	}

	const std::map<int, TerritroyWarGuajiMonsterCfg>::const_iterator iter = m_guaji_monster_cfg_list.find(monster_id);

	if (m_guaji_monster_cfg_list.end() != iter) 
	{
		return &iter->second;
	}

	return NULL;
}

const TerritroyWarActivityEndCfg * TerritoryWarConfig::GetActivityEndCfg(int room_index,short reward_index) const
{
	if (room_index <= 0 || room_index >= 5)
		return NULL;

	if (reward_index < 0)
		return NULL;
	
	const std::map<int, TerritroyWarActivityEndCfg>::const_iterator iter = m_activity_reward_cfg_list[room_index - 1].find(reward_index);

	if (m_activity_reward_cfg_list[room_index - 1].end() != iter) 
	{
		return &iter->second;
	}

	return NULL;
}
