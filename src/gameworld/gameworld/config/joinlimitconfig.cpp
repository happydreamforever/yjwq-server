#include "joinlimitconfig.hpp"
#include "obj/character/role.h"
#include "task/taskpool.h"
#include "other/capability/capability.hpp"

JoinLimitConfig::JoinLimitConfig() 
{
	
}

JoinLimitConfig::~JoinLimitConfig()
{

}

bool JoinLimitConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char errinfo[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(errinfo,"%s: Load LevelLimitConfig Error,\n %s.", path.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + "xml root node error.";
		return false;
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("join_limit");
		if (NULL == root_element)
		{
			*err = path + "xml no join_limit node.";
			return false;
		}

		iRet = this->InitJoinLImitConfig(root_element);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s : InitJoinLImitConfig fail %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("fun_open");
		if (NULL == root_element)
		{
			*err = path + "xml no fun_open node.";
			return false;
		}

		iRet = this->InitFunOpenConfig(root_element);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s : InitFunOpenConfig fail %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

const FunOpenUnit * JoinLimitConfig::GetFunOpenCfg(int open_type)
{
	if (open_type >= 0 && open_type < FUN_OPEN_TYPE_MAX)
	{
		return &m_funopen_cfglist[open_type];
	}

	return NULL;
}

TaskID JoinLimitConfig::GetFunOpenTaskID(int open_type)
{
	if (open_type >= 0 && open_type < FUN_OPEN_TYPE_MAX)
	{
		return m_funopen_cfglist[open_type].task_id;
	}

	return INVALID_TASK_ID;
}

int JoinLimitConfig::GetFunOpenRoleLevel(int open_type)
{
	if (open_type >= 0 && open_type < FUN_OPEN_TYPE_MAX)
	{
		return m_funopen_cfglist[open_type].role_level;
	}

	return MAX_ROLE_LEVEL + 1;
}

int JoinLimitConfig::GetFunOpenParam1(int open_type)
{
	if (open_type >= 0 && open_type < FUN_OPEN_TYPE_MAX)
	{
		return m_funopen_cfglist[open_type].param1;
	}

	return 0;
}

int JoinLimitConfig::GetFunOpenParam2(int open_type)
{
	if (open_type >= 0 && open_type < FUN_OPEN_TYPE_MAX)
	{
		return m_funopen_cfglist[open_type].param2;
	}

	return 0;
}

bool JoinLimitConfig::GetJoinLimit(int main_type, int sub_type, JoinLimitUnit *limit_unit)
{
	if (NULL == limit_unit)
	{
		return false;
	}

	JoinLimitType limit_type(main_type, sub_type);
	long long key = this->JoinLimitTypeToLongLong(limit_type);

	JoinLimitMapIt it = m_limit_map.find(key);
	if (m_limit_map.end() != it)
	{
		*limit_unit = it->second;
		return true;
	}

	return false;
}

bool JoinLimitConfig::GetActivityJoinLimit(int activity_type, JoinLimitUnit *limit_unit)
{
	 bool ret = this->GetJoinLimit(JLMT_ACTIVITY, activity_type, limit_unit);
	 return ret;
}

bool JoinLimitConfig::GetFBJoinLimit(int fb_type, JoinLimitUnit *limit_unit)
{
	bool ret = this->GetJoinLimit(JLMT_TYPE_FB, fb_type, limit_unit);
	return ret;
}

bool JoinLimitConfig::GetOtherJoinLimit(int sub_type, JoinLimitUnit *limit_unit)
{
	bool ret = this->GetJoinLimit(JLMT_OTHER, sub_type, limit_unit);
	return ret;
}

bool JoinLimitConfig::CanJoinActivity(int activity_type, Role *role)
{
	if (NULL == role)
	{
		return false;
	}

	JoinLimitUnit join_limit;
	bool has_limit = this->GetActivityJoinLimit(activity_type, &join_limit);

	if (has_limit)
	{
		return this->CheckCanJoin(join_limit, role);
	}

	return true;
}

bool JoinLimitConfig::CanJoinFB(int fb_type, Role *role)
{
	if (NULL == role)
	{
		return false;
	}

	JoinLimitUnit join_limit;
	bool has_limit = this->GetFBJoinLimit(fb_type, &join_limit);

	if (has_limit)
	{
		return this->CheckCanJoin(join_limit, role);
	}

	return true;
}

bool JoinLimitConfig::CanJoinOther(int sub_type, Role *role)
{
	if (NULL == role)
	{
		return false;
	}

	JoinLimitUnit join_limit;
	bool has_limit = this->GetOtherJoinLimit(sub_type, &join_limit);

	if (has_limit)
	{
		return this->CheckCanJoin(join_limit, role);
	}

	return true;
}

long long JoinLimitConfig::JoinLimitTypeToLongLong(JoinLimitType limit_type)
{
	union ParamToLongLong
	{
		struct
		{
			int m_param_1;
			int m_param_2;
		};

		long long val;
	};

	ParamToLongLong ll;

	ll.m_param_1 = limit_type.main_type;
	ll.m_param_2 = limit_type.sub_type;

	return ll.val;
}

int JoinLimitConfig::InitJoinLImitConfig(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -20000;
	}

	while (NULL != data_element)
	{
		JoinLimitUnit unit;
		if (!GetSubNodeValue(data_element, "type", unit.join_type.main_type) || unit.join_type.main_type <= 0 || unit.join_type.main_type >= JLMT_MAX)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "sub_type", unit.join_type.sub_type) || unit.join_type.sub_type < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "level", unit.level) || unit.level < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "capability", unit.capability) || unit.capability < 0)
		{
			return -4;
		}

		
		long long key = this->JoinLimitTypeToLongLong(unit.join_type);
		JoinLimitMapIt it = m_limit_map.find(key);

		if (m_limit_map.end() != it)
		{
			return -30000;
		}

		m_limit_map[key] = unit;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

bool JoinLimitConfig::CheckCanJoin(const JoinLimitUnit &limit_unit, Role *role)
{
	if (NULL == role)
	{
		return false;
	}

	if (limit_unit.level > 0 && role->GetLevel() < limit_unit.level)
	{
		return false;
	}

	if (limit_unit.capability > 0 && role->GetCapability()->GetTotalCapability() < limit_unit.capability)
	{
		return false;
	}

	return true;
}


int JoinLimitConfig::InitFunOpenConfig(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -20000;
	}

	while (NULL != data_element)
	{
		int fun_open_type = 0;
		if (!GetSubNodeValue(data_element, "fun_type", fun_open_type) || fun_open_type >= FUN_OPEN_TYPE_MAX)
		{
			return -1;
		}

		FunOpenUnit &fun_open_unit = m_funopen_cfglist[fun_open_type];

		if (!GetSubNodeValue(data_element, "task_id", fun_open_unit.task_id))
		{
			return -2;
		}
		if (fun_open_unit.task_id > 0)
		{
			if (NULL == TASKPOOL->GetCfgByTaskID(fun_open_unit.task_id))
			{
				return -3;
			}
		}

		if (!GetSubNodeValue(data_element, "role_level", fun_open_unit.role_level) || fun_open_unit.role_level < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "param1", fun_open_unit.param1) || fun_open_unit.param1 < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "param2", fun_open_unit.param2) || fun_open_unit.param2 < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "opengame_day", fun_open_unit.opengame_day) || fun_open_unit.opengame_day < 0)
		{
			return -7;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

