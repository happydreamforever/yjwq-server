#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "monster/monsterinitparam.h"
#include "skill/skillpool.hpp"
#include "monster/drop/droppool.hpp"
#include "gameworld/checkresourcecenter.hpp"

bool MonsterInitParam::Init(const std::string &configname, std::string &err)
{
	char errinfo[1024] = {0};

	TiXmlDocument document;
	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo, "Load Monster Config Error:%s\n%s",configname.c_str(), document.ErrorDesc());
		err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();

	if (NULL == RootElement)
	{
		err = configname + ": xml node error in root";
		return false;
	}

	// ¿ªÊ¼¼ÓÔØ
	if (!GetSubNodeValue(RootElement, "type", monster_type) || monster_type < MONSTER_TYPE_NORMAL || monster_type >= MONSTER_TYPE_MAX)
	{
		err = configname + ": xml node error in node [monsters->monster->monster_type] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "id", monster_id) || monster_id <= 0)
	{
		err = configname + ": xml node error in node [monsters->monster->id] ";
		return false;
	}

	std::string tmpname;
	if (!GetSubNodeValue(RootElement, "name", tmpname))
	{
		err = configname + ": xml node error in node [monsters->monster->name] ";
		return false;
	}
	if (tmpname == "" || tmpname.length() >= sizeof(monster_name))
	{
		err = configname + ": xml node error in node [monsters->monster->name]: length error";
		return false;
	}
	STRNCPY(monster_name, tmpname.c_str(), sizeof(monster_name));

	if (!GetSubNodeValue(RootElement, "monsterai", ai_type))
	{
		err = configname + ": xml node error in node [monsters->monster->monsterai] ";
		return false;
	}
	if(AITYPE_FOOL != ai_type && AITYPE_STATIC != ai_type && AITYPE_PASSIVE != ai_type && AITYPE_INITIATIVE != ai_type && 
		AITYPE_STAT_INITIAT != ai_type && AITYPE_JUST_RUN != ai_type && AITYPE_JUST_FLEE != ai_type && 
		AITYPE_SPECIALAI_BATTLEFIELD != ai_type && AITYPE_SPECIALAI_GONGCHENGZHAN != ai_type && 
		AITYPE_SPECIALAI_TOWERDEFEND_TEAM_ATTACK != ai_type &&
		AITYPE_CISHA_CAMP1 != ai_type && AITYPE_CISHA_CAMP2 != ai_type && AITYPE_CISHA_CAMP3 != ai_type && 
		AITYPE_GUILDFB_GUARD != ai_type && AITYPE_GUILDFB_ENEMY != ai_type && AITYPE_COIN != ai_type && AITYPE_CROSS_PASTURE_ANIMAL != ai_type &&
		AITYPE_SPECIALAI_TERRITORYWAR_TOWER != ai_type && AITYPE_STATIC_ADD_MIANSHANG_BUFF != ai_type && AITYPE_STATCI_ADD_RECOVER_BUFF != ai_type) 
	{
		err = configname + ": xml node error in node [monsters->monster->monsterai] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "colddown", cold_down) || cold_down <= 0)
	{
		err = configname + ": xml node error in node [monsters->monster->colddown] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "capability", capability) || capability < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->capability] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "hp", hp) || hp <= 0)
	{
		err = configname + ": xml node error in node [monsters->monster->hp] ";
		return false;
	}
	if (!GetSubNodeValue(RootElement, "boss_type", boss_type) || boss_type <= BOSS_TYPE_INVALID || boss_type >= BOSS_TYPE_MAX)
	{
		err = configname + ": xml node error in node [monsters->monster->boss_type] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "gongji", gongji) || gongji < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->gongji] ";
		return false;
	}
	if (!GetSubNodeValue(RootElement, "fangyu", fangyu) || fangyu < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->fangyu] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "mingzhong", mingzhong) || mingzhong < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->mingzhong] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "shanbi", shanbi) || shanbi < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->shanbi] ";
		return false;
	}
	if (!GetSubNodeValue(RootElement, "baoji", baoji) || baoji < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->baoji] ";
		return false;
	}
	if (!GetSubNodeValue(RootElement, "jianren", jianren) || jianren < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->jianren] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "per_jingzhun", per_jingzhun) || per_jingzhun < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->per_jingzhun] ";
		return false;
	}
	if (!GetSubNodeValue(RootElement, "per_baoji", per_baoji) || per_baoji < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->per_baoji] ";
		return false;
	}
	if (!GetSubNodeValue(RootElement, "per_kangbao", per_kangbao) || per_kangbao < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->per_kangbao] ";
		return false;
	}
	if (!GetSubNodeValue(RootElement, "per_pofang", per_pofang) || per_pofang < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->per_pofang] ";
		return false;
	}
	if (!GetSubNodeValue(RootElement, "per_mianshang", per_mianshang) || per_mianshang < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->per_mianshang] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "level", level) || level <= 0)
	{
		err = configname + ": xml node error in node [monsters->monster->level] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "speed", move_speed) || (0 != move_speed && move_speed < 300))
	{
		err = configname + ": xml node error in node [monsters->monster->speed] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "skillid", skillid))
	{
		err = configname + ": xml node error in node [monsters->monster->skillid] ";
		return false;
	}
	if (0 != skillid && NULL == SKILLPOOL->GetSkill(skillid))
	{
		sprintf(errinfo, "%s xml node error in node [monsters->monster->skillid not exist :%d]", configname.c_str(), skillid);
		err = errinfo;
		return false;
	}

	if (!GetSubNodeValue(RootElement, "boss_skill_cond_id", boss_skill_cond_id))
	{
		err = configname + ": xml node error in node [monsters->monster->boss_skill_cond_id] ";
		return false;
	}
	if (0 != boss_skill_cond_id)
	{
		CheckResourceCenter::Instance().GetBossCondSkillCheck()->Add(monster_id, boss_skill_cond_id);
	}

	if (MONSTER_TYPE_BOSS == monster_type && 0 == boss_skill_cond_id)
	{
		err = configname + ": xml node error in node [monsters->monster->boss_skill_cond_id == 0 but is boss] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "run_range", run_range) || run_range < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->run_range] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "aoi_range", aoi_range) || aoi_range < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->aoi_range] ";
		return false;
	}

	if (aoi_range > run_range)
	{
		err = configname + ": xml node error in node [monsters->monster->aoi_range], run_range must be larger then aoi_rang!";
		return false;
	}

	{
		TiXmlElement *dropidListElement = RootElement->FirstChildElement("dropid_list");
		if (NULL == dropidListElement)
		{
			err = configname + ": xml node error in node [monsters->monster->dropid_list NULL]";
			return false;
		}
		if (!this->ReadDropIDList(dropidListElement, dropid_list))
		{
			err = configname + ": xml node error in node [monsters->monster->dropid_list ReadDropIDList FAIL]";
			return false;
		}
	}

	{
		TiXmlElement *firsthitdropidListElement = RootElement->FirstChildElement("firsthit_dropid_list");
		if (NULL == firsthitdropidListElement)
		{
			err = configname + ": xml node error in node [monsters->monster->firsthit_dropid_list NULL]";
			return false;
		}
		if (!this->ReadDropIDList(firsthitdropidListElement, firsthit_dropid_list))
		{
			err = configname + ": xml node error in node [monsters->monster->firsthit_dropid_list ReadDropIDList FAIL]";
			return false;
		}
	}

	{
		TiXmlElement *dpsdropidListElement = RootElement->FirstChildElement("dps_dropid_list");
		if (NULL == dpsdropidListElement)
		{
			err = configname + ": xml node error in node [monsters->monster->dps_dropid_list NULL]";
			return false;
		}
		if (!this->ReadDropIDList(dpsdropidListElement, dps_dropid_list))
		{
			err = configname + ": xml node error in node [monsters->monster->dps_dropid_list ReadDropIDList FAIL]";
			return false;
		}
	}

	{
		TiXmlElement *randdropidListElement = RootElement->FirstChildElement("rand_dropid_list");
		if (NULL == randdropidListElement)
		{
			err = configname + ": xml node error in node [monsters->monster->rand_dropid_list NULL]";
			return false;
		}
		if (!this->ReadDropIDList(randdropidListElement, rand_dropid_list))
		{
			err = configname + ": xml node error in node [monsters->monster->rand_dropid_list ReadDropIDList FAIL]";
			return false;
		}
	}

	{
		if (!GetSubNodeValue(RootElement, "money_drop_count", drop_money_count))
		{
			err = configname + ": xml node error in node [monsters->monster->money_drop_count]";
			return false;
		}

		if (!GetSubNodeValue(RootElement, "money_drop_prob", drop_money_prob))
		{
			err = configname + ": xml node error in node [monsters->monster->money_drop_prob]";
			return false;
		}
	}

	if (!GetSubNodeValue(RootElement, "exp_reward", exp_reward) || exp_reward < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->exp_reward] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "yuanli_reward", yuanli_reward) || yuanli_reward < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->yuanli_reward] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "disappear_time", disappear_time) || disappear_time < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->disappear_time] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "die_notice", die_notice))
	{
		err = configname + ": xml node error in node [monsters->monster->die_notice] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "forbid_capture_by_skill", forbid_capture_by_skill))
	{
		err = configname + ": xml node error in node [monsters->monster->forbid_capture_by_skill] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "is_fix_hurt_on_attack", is_fix_hurt_on_attack))
	{
		err = configname + ": xml node error in node [monsters->monster->is_fix_hurt_on_attack] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "is_forbid_recover", is_forbid_recover))
	{
		err = configname + ": xml node error in node [monsters->monster->is_forbid_recover] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "flush_notice", flush_notice))
	{
		err = configname + ": xml node error in node [monsters->monster->flush_notice] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "walk_point_num", walk_point_num) || walk_point_num < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->walk_point_num] ";
		return false;
	}
 
	if (!GetSubNodeValue(RootElement, "walk_range", walk_range) || walk_range < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->walk_range] ";
		return false;
	}

	if (walk_range > aoi_range)
	{
		err = configname + ": xml node error in node [monsters->monster->walk_range], aoi_rang must be larger then walk_range!";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "auto_reover_per", auto_reover_per) || auto_reover_per < 0 || auto_reover_per > 10000)
	{
		err = configname + ": xml node error in node [monsters->monster->auto_reover_per] ";
		return false;
	}

	if (!GetSubNodeValue(RootElement, "auto_reover_time_gap", auto_reover_time_gap) || auto_reover_time_gap < 0)
	{
		err = configname + ": xml node error in node [monsters->monster->auto_reover_time_gap] ";
		return false;
	}

	return true;
}

bool MonsterInitParam::ReadDropIDList(TiXmlElement *dropListElement, std::vector<UInt16> &dropid_list)
{
	TiXmlElement *dropidElement = dropListElement->FirstChildElement("dropid");
	if (NULL == dropidElement) return false;
	
	while (NULL != dropidElement)
	{
		UInt16 dropid = 0;
		if (!GetNodeValue(dropidElement, dropid)) return false;

		if (0 != dropid) 
		{
			if (NULL == DROPPOOL->GetDropConfig(dropid)) return false;

			dropid_list.push_back(dropid);
			if ((int)dropid_list.size() >= DROP_LIST_MAX_COUNT) return false;
		}

		dropidElement = dropidElement->NextSiblingElement();
	}

	return true;
}

