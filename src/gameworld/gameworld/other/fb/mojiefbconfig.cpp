#include "mojiefbconfig.hpp"
#include "servercommon/configcommon.h"
#include "servercommon/servercommon.h"
#include "monster/monsterpool.h"
#include "checkresourcecenter.hpp"
#include "item/itempool.h"

MoJieFbConfig::MoJieFbConfig()
{	
	m_human_pian_cfg_count = 0;
	m_ai_ren_pian_cfg_count = 0;
	m_jing_ling_pian_cfg_count = 0;			
	m_jing_ling_pian_chapter_cfg_count = 0;	
	m_skill_cfg_count = 0;
}

MoJieFbConfig::~MoJieFbConfig()
{
}

bool MoJieFbConfig::Init(std::string path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = { 0 };
	
	TiXmlDocument document;
	if("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load MoJieFbConfig fail !\n %s", path.c_str(), document.ErrorDesc());
		*err = err_info;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if(NULL == RootElement)
	{
		*err = path + "xml root node error";
		return false;
	}
	
	{
		// 人类篇
		TiXmlElement *root_element = RootElement->FirstChildElement("renlei_pian");
		if(NULL == root_element)
		{
			*err = path + ":no [renlei_pian]";
			return false;
		}

		iRet = this->InitHumanPian(root_element);
		if(iRet)
		{
			sprintf(err_info, "%s: InitRenLeiPian failed %d", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 矮人篇
		TiXmlElement *root_element = RootElement->FirstChildElement("airen_pian");
		if(NULL == root_element)
		{
			*err = path + ":no [airen_pian]";
			return false;
		}

		iRet = this->InitAiRenPian(root_element);
		if(iRet)
		{
			sprintf(err_info, "%s: InitAiRenPian failed %d", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 精灵篇
		TiXmlElement *root_element = RootElement->FirstChildElement("jingling_pian");
		if(NULL == root_element)
		{
			*err = path + ":no [jingling_pian]";
			return false;
		}

		iRet = this->InitJingLingPian(root_element);
		if(iRet)
		{
			sprintf(err_info, "%s: InitJingLingPian failed %d", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 魔戒技能
		TiXmlElement *root_element = RootElement->FirstChildElement("ji_neng");
		if(NULL == root_element)
		{
			*err = path + ":no [ji_neng]";
			return false;
		}

		iRet = this->InitSkillPian(root_element);
		if(iRet)
		{
			sprintf(err_info, "%s: InitSkillPian failed %d", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

int MoJieFbConfig::InitHumanPian(TiXmlElement *RootElement)
{
	TiXmlElement *data_elemnet = RootElement->FirstChildElement("data");
	if(NULL == data_elemnet)
	{
		return -1000;
	}

	int last_fb_id = -1;
	while(NULL != data_elemnet)
	{
		int fb_id = -1;
		if(!GetSubNodeValue(data_elemnet, "fb_id", fb_id) || fb_id != last_fb_id + 1)
		{
			return -1001;
		}

		if(fb_id < 0 || fb_id >= MOJIE_FB_HUMAN_PIAN_MAX_COUNT)
		{
			return -1002;
		}

		last_fb_id = fb_id;

		HumanPianCfg & cfg = m_human_pian_cfg[fb_id];
		cfg.fb_id = fb_id;
		m_human_pian_cfg_count = fb_id;

		if(!GetSubNodeValue(data_elemnet, "enter_pos_x", cfg.enter_pos.x) || cfg.enter_pos.x <= 0)
		{
			return -1003;
		}

		if(!GetSubNodeValue(data_elemnet, "enter_pos_y", cfg.enter_pos.y) || cfg.enter_pos.y <= 0)
		{
			return -1004;
		}
		
		if(!GetSubNodeValue(data_elemnet, "scene_id", cfg.scene_id) || cfg.scene_id < 0)
		{
			return -1005;
		}

		if(!GetSubNodeValue(data_elemnet, "boss_id", cfg.boss_id) || !MONSTERPOOL->IsMonsterExist(cfg.boss_id))
		{
			return -1006;
		}

		if(!GetSubNodeValue(data_elemnet, "born_pos_x", cfg.born_pos.x) || cfg.born_pos.x <= 0)
		{
			return -1007;
		}

		if(!GetSubNodeValue(data_elemnet, "born_pos_y", cfg.born_pos.y) || cfg.born_pos.y <= 0)
		{
			return -1008;
		}

		if(!GetSubNodeValue(data_elemnet, "mojie_id", cfg.mojie_id) || NULL != ITEMPOOL->GetItem(cfg.mojie_id))
		{
			return -1009;
		}

		data_elemnet = data_elemnet->NextSiblingElement();

	}

	return 0;
}

int MoJieFbConfig::InitAiRenPian(TiXmlElement *RootElement)
{
	TiXmlElement *data_elemnet = RootElement->FirstChildElement("data");
	if(NULL == data_elemnet)
	{
		return -1000;
	}

	int last_fb_id = -1;
	while(NULL != data_elemnet)
	{
		int fb_id = -1;
		if(!GetSubNodeValue(data_elemnet, "fb_id", fb_id) || fb_id != last_fb_id + 1)
		{
			return -1001;
		}

		if(fb_id < 0 || fb_id >= MOJIE_FB_HUMAN_PIAN_MAX_COUNT)
		{
			return -1002;
		}

		last_fb_id = fb_id;

		AiRenPianCfg & cfg = m_ai_ren_pian_cfg[fb_id];
		cfg.fb_id = fb_id;
		m_ai_ren_pian_cfg_count = fb_id;

		if(!GetSubNodeValue(data_elemnet, "enter_pos_x", cfg.enter_pos.x) || cfg.enter_pos.x <= 0)
		{
			return -1003;
		}

		if(!GetSubNodeValue(data_elemnet, "enter_pos_y", cfg.enter_pos.y) || cfg.enter_pos.y <= 0)
		{
			return -1004;
		}

		if(!GetSubNodeValue(data_elemnet, "scene_id", cfg.scene_id) || cfg.scene_id < 0)
		{
			return -1005;
		}

		if(!GetSubNodeValue(data_elemnet, "boss_id", cfg.boss_id) || !MONSTERPOOL->IsMonsterExist(cfg.boss_id))
		{
			return -1006;
		}

		if(!GetSubNodeValue(data_elemnet, "born_pos_x", cfg.born_pos.x) || cfg.born_pos.x <= 0)
		{
			return -1007;
		}

		if(!GetSubNodeValue(data_elemnet, "born_pos_y", cfg.born_pos.y) || cfg.born_pos.y <= 0)
		{
			return -1008;
		}

		if(!GetSubNodeValue(data_elemnet, "mojie_id", cfg.mojie_id) || NULL != ITEMPOOL->GetItem(cfg.mojie_id))
		{
			return -1009;
		}

		data_elemnet = data_elemnet->NextSiblingElement();

	}
	
	return 0;
}

int MoJieFbConfig::InitJingLingPian(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if(NULL == data_element)
	{
		return -1000;
	}
	
	int chapter = -1;
	int last_chapter = 0;
	int task = -1;
	int last_task = -1;
	
	while(NULL != data_element)
	{
		if (!GetSubNodeValue(data_element, "chapter", chapter) || chapter < 0 || chapter >= MOJIE_FB_SKILL_PIAN_ZHANGJIE_MAX_COUNT)
		{
			return -1001;
		}
		
		if (chapter != last_chapter)
		{
			last_chapter = chapter;
			last_task = -1;
		}
		
		if (!GetSubNodeValue(data_element, "task", task) || task < 0 || task != last_task + 1 || task >= MOJIE_FB_JINGLING_PIAN_ZHANGJIE_TASK_MAX_COUNT)
		{
			return -1002;
		}

		last_task = task;

		m_jing_ling_pian_cfg[chapter].chapter = chapter;
		JingLingPianCfg::TaskConfig &cfg = m_jing_ling_pian_cfg[chapter].task_list[task];
		cfg.task = task;
		m_jing_ling_pian_chapter_cfg_count = chapter;

		if(!GetSubNodeValue(data_element, "id", cfg.id) || cfg.id < 0)
		{
			return -1010;
		}

		if(!GetSubNodeValue(data_element, "param1", cfg.param1) || cfg.param1 < 0)
		{
			return -1004;
		}

		if(!GetSubNodeValue(data_element, "param2", cfg.param2) || cfg.param2 < 0)
		{
			return -1005;
		}

		if(!GetSubNodeValue(data_element, "param3", cfg.param3) || cfg.param3 < 0)
		{
			return -1006;
		}
		
		TiXmlElement *itemellment = data_element->FirstChildElement("reward_item1");
		ItemID itemid = 0;
		if(NULL != itemellment && GetSubNodeValue(itemellment, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid))
		{
			if(!cfg.reward1.ReadConfig(itemellment))
			{
				return -1007;
			}
		}
		else
		{
			return -1008;
		}

		itemellment = data_element->FirstChildElement("reward_item2");
		itemid = 0;
		if(NULL != itemellment && GetSubNodeValue(itemellment, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid))
		{
			if(!cfg.reward2.ReadConfig(itemellment))
			{
				return -1009;
			}
		}
		else
		{
			return -1010;
		}

		if(!GetSubNodeValue(data_element, "mojie_id", cfg.mojie_id) || cfg.mojie_id < 0 || cfg.mojie_id > MOJIE_FB_SKILL_MAX_COUNT)
		{
			return -1011;
		}

		if(!GetSubNodeValue(data_element, "desc", cfg.task_desc))
		{
			return -1012;
		}
		
		m_jing_ling_pian_cfg[chapter].task_list_count = task;
		m_jing_ling_pian_cfg_count = cfg.id;

		data_element = data_element->NextSiblingElement();
	}
	
	return 0;
}

int MoJieFbConfig::InitSkillPian(TiXmlElement *RootElement)
{
	TiXmlElement *data_elemnet = RootElement->FirstChildElement("data");
	if(NULL == data_elemnet)
	{
		return -1000;
	}

	int last_mojie_id = -1;
	while(NULL != data_elemnet)
	{
		int mojie_id = -1;
		if(!GetSubNodeValue(data_elemnet, "mojie_id", mojie_id) || mojie_id != last_mojie_id + 1)
		{
			return -1001;
		}

		if(mojie_id < 0 || mojie_id >= MOJIE_FB_SKILL_MAX_COUNT)
		{
			return -1002;
		}

		last_mojie_id = mojie_id;
		m_skill_cfg_count = mojie_id;

		MoJieSkillCfg & cfg = m_skill_cfg[mojie_id];

		if(!GetSubNodeValue(data_elemnet, "mojie_jineng_type", cfg.mojie_jineng_type) || cfg.mojie_jineng_type < 0)
		{
			return -1003;
		}

		if(!GetSubNodeValue(data_elemnet, "param_a", cfg.param_a) || cfg.param_a < 0)
		{
			return -1004;
		}

		if(!GetSubNodeValue(data_elemnet, "param_b", cfg.param_b) || cfg.param_b < 0)
		{
			return -1005;
		}

		if(!GetSubNodeValue(data_elemnet, "param_c", cfg.param_c) || cfg.param_c < 0)
		{
			return -1006;
		}

		if(!GetSubNodeValue(data_elemnet, "param_d", cfg.param_d) || cfg.param_d < 0)
		{
			return -1007;
		}

		data_elemnet = data_elemnet->NextSiblingElement();

	}
	return 0;
}

const JingLingPianCfg::TaskConfig * MoJieFbConfig::GetJingLingCfgToParam(int chapter, int param1, int param2, int param3)
{
	if(chapter < 0 || chapter >= MOJIE_FB_SKILL_PIAN_ZHANGJIE_MAX_COUNT || chapter >= m_jing_ling_pian_chapter_cfg_count)
	{
		return NULL;
	}

	int size = m_jing_ling_pian_cfg[chapter].task_list_count;

	if(MOJIEFB_FANGYU_TASK == chapter)
	{
		for (int i = size - 1; i >= 0; i --)
		{
			if (param1 >= m_jing_ling_pian_cfg[chapter].task_list[i].param1)
			{
				return &m_jing_ling_pian_cfg[chapter].task_list[i];
			}
		}
	}

	else if(MOJIEFB_ZHUANGBEI_TASK == chapter)
	{
		for(int i = 0; i < size; i ++ )
		{
			JingLingPianCfg::TaskConfig &task_cfg = m_jing_ling_pian_cfg[chapter].task_list[i];
			
			if(param1 == task_cfg.param1 && param2 == task_cfg.param2 && param3 == task_cfg.param3)
			{
				return &m_jing_ling_pian_cfg[chapter].task_list[i];
			}
		}
	}

	else if(MOJIEFB_BOSS_TASK == chapter)
	{
		for(int i = 0; i < size; i ++ )
		{
			if(param1 == m_jing_ling_pian_cfg[chapter].task_list[i].param1)
			{
				return &m_jing_ling_pian_cfg[chapter].task_list[i];
			}
		}
	}

	else if(MOJIEFB_SHENZHU_TASK  == chapter)
	{
		for(int i = 0; i < size; i ++ )
		{
			if(param1 == m_jing_ling_pian_cfg[chapter].task_list[i].param1)
			{
				return &m_jing_ling_pian_cfg[chapter].task_list[i];
			}
		}
	}
	
	return NULL;
}

const HumanPianCfg * MoJieFbConfig::GetHumanPianCfg(int fb_id)
{
	if(fb_id < 0 || fb_id >= m_human_pian_cfg_count || fb_id >= MOJIE_FB_HUMAN_PIAN_MAX_COUNT)
	{
		return NULL;
	}
	return &m_human_pian_cfg[fb_id];
}

const AiRenPianCfg * MoJieFbConfig::GetAiRenCfg(int fb_id)
{
	if(fb_id < 0 || fb_id >= m_ai_ren_pian_cfg_count || fb_id >= MOJIE_FB_AIREN_PIAN_MAX_COUNT)
	{
		return NULL;
	}
	return &m_ai_ren_pian_cfg[fb_id];
}

const JingLingPianCfg * MoJieFbConfig::GetJingLingCfg(int fb_id)// 返回章节
{
	if(fb_id < 0 || fb_id >= m_jing_ling_pian_chapter_cfg_count || fb_id >= MOJIE_FB_SKILL_PIAN_ZHANGJIE_MAX_COUNT)
	{
		return NULL;
	}
	return &m_jing_ling_pian_cfg[fb_id];
}

const MoJieSkillCfg * MoJieFbConfig::GetMoJieCfg(int id)
{
	if(id < 0 || id >= m_skill_cfg_count)
	{
		return NULL;
	}
	return &m_skill_cfg[id];
}