#include "monster_hurt_hp_config.h"
#include "monster/monsterpool.h"

bool MonsterHurtHpConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = { 0 };

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load MonsterHurtHpConfig fail !\n %s", path.c_str(), document.ErrorDesc());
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
		TiXmlElement *root_element = RootElement->FirstChildElement("monster_max_hurt_hp");
		if (NULL == root_element)
		{
			*err = path + " xml not other node ";
			return false;
		}

		iRet = this->initHurtCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s initHurtCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

int MonsterHurtHpConfig::initHurtCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	while (NULL != dataElement)
	{
		int monster_id = 0;
		if (!GetSubNodeValue(dataElement, "monster_id", monster_id) || !MONSTERPOOL->IsMonsterExist(monster_id))
		{
			return -1;
		}

		HurtConfig& hurt_cfg = hurt_cfg_map[monster_id];

		hurt_cfg.monster_id = monster_id;

		if (!GetSubNodeValue(dataElement, "percent", hurt_cfg.percent) || hurt_cfg.percent < 0)
		{
			return -2;
		}

		dataElement = dataElement->NextSiblingElement();

	}

	return 0;
}

HurtConfig* MonsterHurtHpConfig::getConfig(UInt16 monster_id)
{
	hurt_cfg_iter iter = hurt_cfg_map.find(monster_id);
	if (iter != hurt_cfg_map.end())
	{
		return &(iter->second);
	}
	return NULL;
}