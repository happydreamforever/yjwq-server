#include "yaoshoujitanteamfbconfig.hpp"
#include <string>
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"
#include "monster/monsterpool.h"
#include "protocal/msgfb.h"

YaoShouJiTanTeamFbConfig::YaoShouJiTanTeamFbConfig()
{

}

YaoShouJiTanTeamFbConfig::~YaoShouJiTanTeamFbConfig()
{

}

bool YaoShouJiTanTeamFbConfig::Init(std::string path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load TeamFBConfig fail !\n %s", path.c_str(), document.ErrorDesc());
		*err = err_info;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + " xml root node error";
		return false;
	}

	{
		// ÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("mode_list");
		if (NULL == root_element)
		{
			*err = path + " xml not reward node ";
			return false;
		}

		iRet = this->InitModeList(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitModeList fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// ¹ÖÎïÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("monster");
		if (NULL == root_element)
		{
			*err = path + " xml not [monster] node ";
			return false;
		}

		iRet = this->InitMonsterCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitMonsterCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// ¹ÖÎïµôÂäÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("monster_drop");
		if (NULL == root_element)
		{
			*err = path + " xml not [monster_drop] node ";
			return false;
		}

		iRet = this->InitMonsterDropCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitMonsterDropCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

int YaoShouJiTanTeamFbConfig::InitModeList(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int last_mode = -1;
	while (NULL != data_element)
	{
		YaoShouJiTanTeamFBModeConfig cfg_item;

		if (!GetSubNodeValue(data_element, "mode", cfg_item.mode) || cfg_item.mode - last_mode != 1 || cfg_item.mode >= TEAM_FB_MAX_MODE)
		{
			return -1;
		}
		last_mode = cfg_item.mode;

		if (!GetSubNodeValue(data_element, "scene_id", cfg_item.scene_id) || cfg_item.scene_id <= 0)
		{
			return -2;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg_item.scene_id);

		if (!GetSubNodeValue(data_element, "birth_pos_x", cfg_item.enter_pos.x) || cfg_item.enter_pos.x <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "birth_pos_y", cfg_item.enter_pos.y) || cfg_item.enter_pos.y <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "free_join_times", cfg_item.free_join_times) || cfg_item.free_join_times <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "boss_id", cfg_item.boss_id) || !MONSTERPOOL->IsMonsterExist(cfg_item.boss_id))
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "boss_pos_x", cfg_item.boss_pos.x) || cfg_item.boss_pos.x <= 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "boss_pos_y", cfg_item.boss_pos.y) || cfg_item.boss_pos.y <= 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "change_time_gap", cfg_item.change_time_gap) || cfg_item.change_time_gap <= 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(data_element, "boss_js_per", cfg_item.boss_js_per) || cfg_item.boss_js_per <= 0)
		{
			return -10;
		}
		
		TiXmlElement *Itemelement = data_element->FirstChildElement("reward_item1");
		ItemID itemid = 0;
		if (NULL != Itemelement && GetSubNodeValue(Itemelement, "item_id", itemid) && itemid > 0)
		{
			if (!cfg_item.reward_item1.ReadConfig(Itemelement))
			{
				return -20;
			}
		}

		Itemelement = data_element->FirstChildElement("reward_item2");
		itemid = 0;
		if (NULL != Itemelement && GetSubNodeValue(Itemelement, "item_id", itemid) && itemid > 0)
		{
			if (!cfg_item.reward_item2.ReadConfig(Itemelement))
			{
				return -21;
			}
		}

		Itemelement = data_element->FirstChildElement("reward_item3");
		itemid = 0;
		if (NULL != Itemelement && GetSubNodeValue(Itemelement, "item_id", itemid) && itemid > 0)
		{
			if (!cfg_item.reward_item3.ReadConfig(Itemelement))
			{
				return -22;
			}
		}
		
		m_teamfb_mode_vec.push_back(cfg_item);
		data_element = data_element->NextSiblingElement();
	}

	if (static_cast<int>(m_teamfb_mode_vec.size()) > TEAM_FB_MAX_MODE)
	{
		return -100;
	}

	return 0;
}

int YaoShouJiTanTeamFbConfig::InitMonsterCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int mode = -1;
	int wave = 0;

	while (NULL != data_element)
	{
		if (!GetSubNodeValue(data_element, "mode", mode) || mode < TEAM_FB_MODE_EASY || mode >= TEAM_FB_MAX_MODE)
		{
			return -1;
		}

		YaoshoujitanMonsterConfig &monster_cfg = m_monster_cfg_list[mode];

		if (!GetSubNodeValue(data_element, "wave", wave) || wave <= 0 || wave > YAOSHOUJITAN_WAVE_COUNT_MAX || wave != monster_cfg.wave_count + 1)
		{
			return -2;
		}

		YaoshoujitanMonsterConfig::WaveConfig &wave_cfg = monster_cfg.wave_cfg_list[wave];
		wave_cfg.wave = wave;

		if (!GetSubNodeValue(data_element, "monster_id", wave_cfg.monster_id) || wave_cfg.monster_id <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "pos_x", wave_cfg.pos.x) || wave_cfg.pos.x <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "pos_y", wave_cfg.pos.y) || wave_cfg.pos.y <= 0)
		{
			return -5;
		}

		++monster_cfg.wave_count;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int YaoShouJiTanTeamFbConfig::InitMonsterDropCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int monster_id = 0;

	while (NULL != data_element)
	{
		if (!GetSubNodeValue(data_element, "monster_id", monster_id) || monster_id <= 0)
		{
			return -1;
		}

		YaoshoujitanMonsterDropCfg::DropConfig drop_cfg;

		if (!GetSubNodeValue(data_element, "level_limit", drop_cfg.level_limit) || drop_cfg.level_limit <= 0)
		{
			return -2;
		}

		TiXmlElement *drop_id_list_element = data_element->FirstChildElement("drop_id_list");
		if (nullptr == drop_id_list_element)
		{
			return -3;
		}

		TiXmlElement *drop_id_element = drop_id_list_element->FirstChildElement("dropid");
		if (nullptr == drop_id_element)
		{
			return -4;
		}

		while (nullptr != drop_id_element)
		{
			int drop_id = 0;
			if (GetNodeValue(drop_id_element, drop_id) && drop_id > 0)
			{
				drop_cfg.drop_id_vec.push_back(drop_id);
			}
			else
			{
				break;
			}
			
			drop_id_element = drop_id_element->NextSiblingElement();
		}

		std::map<int, YaoshoujitanMonsterDropCfg>::iterator it = m_monster_drop_cfg_map.find(monster_id);
		if (m_monster_drop_cfg_map.end() == it)
		{
			YaoshoujitanMonsterDropCfg monster_drop_cfg;
			monster_drop_cfg.drop_cfg_list[monster_drop_cfg.drop_cfg_count] = drop_cfg;
			++monster_drop_cfg.drop_cfg_count;

			m_monster_drop_cfg_map.insert(std::make_pair(monster_id, monster_drop_cfg));
		}
		else
		{
			YaoshoujitanMonsterDropCfg &monster_drop_cfg = it->second;
			if (monster_drop_cfg.drop_cfg_count >= YAOSHOUJITAN_LEVEL_STAGE_COUNT)
			{
				return -5;
			}

			// ±£Ö¤µÈ¼¶µÝÔö
			if (monster_drop_cfg.drop_cfg_count > 0)
			{
				if (monster_drop_cfg.drop_cfg_list[monster_drop_cfg.drop_cfg_count - 1].level_limit >= drop_cfg.level_limit)
				{
					return -6;
				}
			}

			monster_drop_cfg.drop_cfg_list[monster_drop_cfg.drop_cfg_count++] = drop_cfg;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

const YaoShouJiTanTeamFBModeConfig *YaoShouJiTanTeamFbConfig::GetFbModeCfg(int mode)
{
	int size = static_cast<int>(m_teamfb_mode_vec.size());
	if (mode < 0 || mode >= size)
	{
		return NULL;
	}

	return &m_teamfb_mode_vec[mode];
}


int YaoShouJiTanTeamFbConfig::GetModeBySceneId(int scene_id)
{
	int size = static_cast<int>(m_teamfb_mode_vec.size());
	for (int i = 0; i < size; ++ i)
	{
		if (scene_id == m_teamfb_mode_vec[i].scene_id)
		{
			return m_teamfb_mode_vec[i].mode;
		}
	}

	return 0;
}

const int YaoShouJiTanTeamFbConfig::GetWaveCount(int mode)
{
	if (mode < 0 || mode >= TEAM_FB_MAX_MODE)
	{
		return 0;
	}

	return m_monster_cfg_list[mode].wave_count;
}

const YaoshoujitanMonsterConfig::WaveConfig * YaoShouJiTanTeamFbConfig::GetWaveCfg(int mode, int wave)
{
	if (mode < 0 || mode >= TEAM_FB_MAX_MODE || wave <= 0 || wave > YAOSHOUJITAN_WAVE_COUNT_MAX)
	{
		return nullptr;
	}

	if (wave > m_monster_cfg_list[mode].wave_count || wave != m_monster_cfg_list[mode].wave_cfg_list[wave].wave)
	{
		return nullptr;
	}

	return &m_monster_cfg_list[mode].wave_cfg_list[wave];
}

const YaoshoujitanMonsterDropCfg::DropConfig * YaoShouJiTanTeamFbConfig::GetMonsterDropCfg(int monster_id, int role_level)
{
	std::map<int, YaoshoujitanMonsterDropCfg>::iterator it = m_monster_drop_cfg_map.find(monster_id);
	if (m_monster_drop_cfg_map.end() == it)
	{
		return nullptr;
	}

	YaoshoujitanMonsterDropCfg &monster_drop_cfg = it->second;

	for (int i = 0; i < monster_drop_cfg.drop_cfg_count && i < YAOSHOUJITAN_LEVEL_STAGE_COUNT; ++i)
	{
		if (role_level <= monster_drop_cfg.drop_cfg_list[i].level_limit)
		{
			return &monster_drop_cfg.drop_cfg_list[i];
		}
	}

	return nullptr;
}

void YaoShouJiTanTeamFbConfig::GetDailyFindReward(int *item_count, ItemConfigData item_list[DailyFindRewardItem::ITEM_MAX_COUNT], int reward_factor)
{
	if (NULL == item_count) return;
	
	UNSTD_STATIC_CHECK(DailyFindRewardItem::ITEM_MAX_COUNT >= 3);

	const YaoShouJiTanTeamFBModeConfig *mode_cfg = this->GetFbModeCfg(TEAM_FB_MODE_EASY);
	int index = 0;
	if (NULL != mode_cfg)
	{
		item_list[index].item_id = mode_cfg->reward_item1.item_id;
		item_list[index].num = mode_cfg->reward_item1.num * reward_factor;
		item_list[index].is_bind = mode_cfg->reward_item1.is_bind;

		index += 1;
		item_list[index].item_id = mode_cfg->reward_item2.item_id;
		item_list[index].num = mode_cfg->reward_item2.num * reward_factor;
		item_list[index].is_bind = mode_cfg->reward_item2.is_bind;

		index += 1;
		item_list[index].item_id = mode_cfg->reward_item3.item_id;
		item_list[index].num = mode_cfg->reward_item3.num * reward_factor;
		item_list[index].is_bind = mode_cfg->reward_item3.is_bind;

		*item_count = index + 1;
	}
}

