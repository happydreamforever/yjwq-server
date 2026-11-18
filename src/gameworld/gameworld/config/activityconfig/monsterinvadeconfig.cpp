#include "monsterinvadeconfig.hpp"
#include "gamecommon.h"
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"
#include "obj/character/monster.h"
#include "monster/monsterpool.h"
#include "world.h"
#include "scene/scene.h"
#include "scene/map.h"
#include "scene/worldshadow/worldshadow.hpp"

MonsterInvadeConfig::MonsterInvadeConfig() : m_refresh_interval_s(0), m_monster_count(0)
{
	memset(m_monster_list, 0, sizeof(m_monster_list));
}

MonsterInvadeConfig::~MonsterInvadeConfig()
{

}

bool MonsterInvadeConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load MonsterInvadeConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = configname + ": xml root node error.";
		return false;
	}

	{
		// 
		TiXmlElement *pos_element = RootElement->FirstChildElement("position");
		if (NULL == pos_element)
		{
			*err = configname + ": no [position].";
			return false;
		}

		iRet = this->InitPosCfg(pos_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitPosCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 
		TiXmlElement *monster_element = RootElement->FirstChildElement("monsterlist");
		if (NULL == monster_element)
		{
			*err = configname + ": no [monsterlist].";
			return false;
		}

		iRet = this->InitMonsterCfg(monster_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitMonsterCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 
		TiXmlElement *other_element = RootElement->FirstChildElement("other");
		if (NULL == other_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		iRet = this->InitOtherCfg(other_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOtherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int MonsterInvadeConfig::InitPosCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		PosItem positem;

		if (!GetSubNodeValue(dataElement, "scene_id", positem.scene_id))
		{
			return -1;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(positem.scene_id);

		if (!GetSubNodeValue(dataElement, "pos_x", positem.born_pos.x))
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", positem.born_pos.y))
		{
			return -3;
		}

		m_pos_vec.push_back(positem);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int MonsterInvadeConfig::InitMonsterCfg(TiXmlElement *RootElement)
{
	m_monster_count = 0;

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		if (m_monster_count >= MAX_MONSTER_COUNT)
		{
			break;
		}

		int monster_id = 0;

		if (!GetSubNodeValue(dataElement, "monster_id", monster_id) || 
			!MONSTERPOOL->IsMonsterExist(monster_id))
		{
			return -1;
		}

		m_monster_list[m_monster_count++] = monster_id;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int MonsterInvadeConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL != dataElement)
	{
		if (!GetSubNodeValue(dataElement, "refresh_interval_s", m_refresh_interval_s) )
		{
			return -1;
		}
	}

	return 0;
}

void MonsterInvadeConfig::RefreshAll()
{
	for (std::vector<PosItem>::iterator iter = m_pos_vec.begin(); iter != m_pos_vec.end(); ++iter)
	{
		PosItem &pos_item = *iter;

		Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(pos_item.scene_id, 0);
		if (NULL == scene)
		{
			continue;
		}

		int monster_id = this->RandMonster();
		if (monster_id <= 0)
		{
			continue;
		}

		if (scene->GetMap()->Validate(Obj::OBJ_TYPE_ROLE, pos_item.born_pos.x, pos_item.born_pos.y))
		{
			int add_maxhp = 0, add_gongji = 0, add_fangyu = 0;
			
			this->CalcMonsterAddAttrs(monster_id, &add_maxhp, &add_gongji, &add_fangyu);
			MONSTERPOOL->CreateMonster(monster_id, scene, pos_item.born_pos, add_maxhp, add_gongji, add_fangyu);
		}
	}
}

int MonsterInvadeConfig::RandMonster()
{
	if (m_monster_count <= 0)
	{
		return 0;
	}

	int rand_val = rand() % m_monster_count;
	if (rand_val >= 0 && rand_val < m_monster_count)
	{
		return m_monster_list[rand_val];
	}

	return 0;
}


void MonsterInvadeConfig::CalcMonsterAddAttrs(int monster_id, int *add_maxhp, int *add_gongji, int *add_fangyu)
{
	if (monster_id <= 0 || NULL == add_maxhp || NULL == add_fangyu || NULL == add_gongji) return;

	*add_maxhp = 0; *add_gongji = 0; *add_fangyu = 0;
}

