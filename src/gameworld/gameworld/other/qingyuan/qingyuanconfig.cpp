#include "qingyuanconfig.hpp"
#include "servercommon/configcommon.h"
#include "servercommon/servercommon.h"
#include "monster/monsterpool.h"
#include "checkresourcecenter.hpp"
#include "item/itempool.h"
#include "equipment/equipment.h"
#include "item/itemgriddata.h"
#include <algorithm>
#include "config/gameconfigcommon/gameconfigcommon.h"

QingyuanConfig::QingyuanConfig() : m_qingyuan_card_max_id(0), m_bless_price_gold(0), m_equip_max_id(0), m_couple_halo_max_type_count(0), 
	m_hunli_type_cfg_list_count(0), m_marry_max_level(0), m_question_npc_cfg_count(0), m_question_rank_cfg_count(0)
{
}

QingyuanConfig::~QingyuanConfig()
{
}

bool QingyuanConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load Qingyuan Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		TiXmlElement *other_element = RootElement->FirstChildElement("other");
		if (NULL == other_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		iRet = InitOtherConfig(other_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOtherConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *marry_element = RootElement->FirstChildElement("marry_cfg");
		if (NULL == marry_element)
		{
			*err = configname + ": no [marry_cfg].";
			return false;
		}

		iRet = InitMarryConfig(marry_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitMarryConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *waves_element = RootElement->FirstChildElement("waves_count");
		if (NULL == waves_element)
		{
			*err = configname + ": no [waves_count].";
			return false;
		}

		iRet = InitMonsterWaveConfig(waves_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitMonsterWaveConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *pos_element = RootElement->FirstChildElement("monster_pos");
		if (NULL == pos_element)
		{
			*err = configname + ": no [monster_pos].";
			return false;
		}

		iRet = InitMonsterPosConfig(pos_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitMonsterPosConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *reward_element = RootElement->FirstChildElement("qingyuan_fb_reward");
		if (NULL == reward_element)
		{
			*err = configname + ": no [qingyuan_fb_reward].";
			return false;
		}

		iRet = initFBRewardConfig(reward_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: initFBRewardConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *buff_element = RootElement->FirstChildElement("qingyuan_fb_buff");
		if (NULL == buff_element)
		{
			*err = configname + ": no [qingyuan_fb_buff].";
			return false;
		}

		iRet = initFBBuffConfig(buff_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: initFBBuffConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *pos_element = RootElement->FirstChildElement("uplevel");
		if (NULL == pos_element)
		{
			*err = configname + ": no [uplevel].";
			return false;
		}

		iRet = InitEquipUpLevelConfig(pos_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitEquipUpLevelConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *pos_element = RootElement->FirstChildElement("uplevel_stuff");
		if (NULL == pos_element)
		{
			*err = configname + ": no [uplevel_stuff].";
			return false;
		}

		iRet = InitEquipUpLevelStuffConfig(pos_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitEquipUpLevelStuffConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *pos_element = RootElement->FirstChildElement("uplevel_gold");
		if (NULL == pos_element)
		{
			*err = configname + ": no [uplevel_gold].";
			return false;
		}

		iRet = InitEquipUpLevelGoldConfig(pos_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitEquipUpLevelGoldConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *hunyan_cfg_element = RootElement->FirstChildElement("hunyan_cfg");
		if (NULL == hunyan_cfg_element)
		{
			*err = configname + ": no [hunyan_cfg].";
			return false;
		}

		iRet = InitHunyanConfig(hunyan_cfg_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitHunyanConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *hunyan_gather_cfg_element = RootElement->FirstChildElement("hunyan_gather_cfg");
		if (NULL == hunyan_gather_cfg_element)
		{
			*err = configname + ": no [hunyan_gather_cfg].";
			return false;
		}

		iRet = InitHunyanGatherConfig(hunyan_gather_cfg_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitHunyanGatherConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

// 	{
// 		// 情缘卡牌
// 		TiXmlElement *root_element = RootElement->FirstChildElement("qingyuan_card_cfg");
// 		if (NULL == root_element)
// 		{
// 			*err = configname + ": no [qingyuan_card_cfg].";
// 			return false;
// 		}
// 
// 		iRet = InitQingyuanCardConfig(root_element);
// 		if (iRet)
// 		{
// 			sprintf(errinfo,"%s: InitQingyuanCardConfig failed %d", configname.c_str(), iRet);
// 			*err = errinfo;
// 			return false;
// 		}
// 	}

	{
		// 蜜月祝福奖励
		TiXmlElement *bless_reward_cfg_element = RootElement->FirstChildElement("honeymoon_reward");
		if (NULL == bless_reward_cfg_element)
		{
			*err = configname + ": no [honeymoon_reward].";
			return false;
		}
		
			iRet = InitBlessRewardConfig(bless_reward_cfg_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitBlessRewardConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		//祝福价格
		TiXmlElement *bless_price_cfg_element = RootElement->FirstChildElement("bless_price");
		if (NULL == bless_price_cfg_element)
		{
			*err = configname + ": no [bless_price].";
			return false;
		}

		iRet = initBlessPriceGoldConfig(bless_price_cfg_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: initBlessPriceGoldConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		//婚宴活动
		TiXmlElement *hunyan_activiry_cfg_element = RootElement->FirstChildElement("hunyan_activity");
		if (NULL == hunyan_activiry_cfg_element)
		{
			*err = configname + ": no [hunyan_activity].";
			return false;
		}

		iRet = initHunyanActiviryConfig(hunyan_activiry_cfg_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: initHunyanActiviryConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *hunli_type_element = RootElement->FirstChildElement("hunli_type");
		if (NULL == hunli_type_element)
		{
			*err = configname + ": no [hunli_type].";
			return false;
		}

		iRet = initHunliTypeConfig(hunli_type_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: initHunliTypeConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *equip_cfg_element = RootElement->FirstChildElement("love_contract");
		if (NULL == equip_cfg_element)
		{
			*err = configname + ": no [love_contract].";
			return false;
		}

		iRet = InitLoveContractReward(equip_cfg_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitLoveContractReward failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("phq_random_pos");
		if (NULL == element)
		{
			*err = configname + ": no [phq_random_pos].";
			return false;
		}

		iRet = InitPhqRandomPos(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitPhqRandomPos failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("hongbao_random_pos");
		if (NULL == element)
		{
			*err = configname + ": no [hongbao_random_pos].";
			return false;
		}

		iRet = InitHongbaoRandomPos(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitHongbaoRandomPos failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("couple_halo_cfg");
		if (NULL == element)
		{
			*err = configname + ": no [couplehalo_cfg].";
			return false;
		}

		iRet = InitCoupleHaloLevelConfig(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitCoupleHaloLevelConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("marry_level_cfg");
		if (NULL == element)
		{
			*err = configname + ": no [marry_level_cfg].";
			return false;
		}

		iRet = InitMarryLevelConfig(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitMarryLevelConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("qingyuan_equip_handbook");
		if (NULL == element)
		{
			*err = configname + ": no [qingyuan_equip_handbook].";
			return false;
		}

		iRet = InitQingyuanEquipSuitConfig(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitQingyuanEquipSuitConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("question_npc_pos");
		if (NULL == element)
		{
			*err = configname + ": no [question_npc_pos] node.\n";
			return false;
		}

		iRet = InitQuestionNpcConfig(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitQuestionNpcConfig failed %d \n", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("question");
		if (NULL == element)
		{
			*err = configname + ": no [question] node.\n";
			return false;
		}

		iRet = InitQuestionConfig(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitQuestionConfig failed %d \n", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("question_rank");
		if (NULL == element)
		{
			*err = configname + ": no [question_rank] node.\n";
			return false;
		}

		iRet = InitQuestionRankConfig(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitQuestionRankConfig failed %d \n", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 预约时间配置
		TiXmlElement *time_element = RootElement->FirstChildElement("wedding_yuyue_time");
		if (NULL == time_element)
		{
			*err = configname + ": no [yuyue_time]";
			return false;
		}

		iRet = InitWeddingYuYueTimeCfg(time_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitWeddingYuYueTimeCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 情缘限时礼包
		TiXmlElement *time_element = RootElement->FirstChildElement("timelimit_buy");
		if (NULL == time_element)
		{
			*err = configname + ": no [timelimit_buy]";
			return false;
		}

		iRet = InitTimeLimitBuyCfg(time_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitTimeLimitBuyCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int QingyuanConfig::InitOtherConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	if (!GetSubNodeValue(dataElement, "marry_limit_level", m_other_cfg.marry_limit_level) || m_other_cfg.marry_limit_level <= 0 || m_other_cfg.marry_limit_level > MAX_ROLE_LEVEL)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "marry_limit_intimacy", m_other_cfg.marry_limit_intimacy) || m_other_cfg.marry_limit_intimacy < 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "scene_id", m_other_cfg.scene_id) || m_other_cfg.scene_id <= 0)
	{
		return -3;
	}
	CheckResourceCenter::Instance().GetSceneCheck()->Add(m_other_cfg.scene_id);

	if (!GetSubNodeValue(dataElement, "pos_x", m_other_cfg.birth_pos_x) || m_other_cfg.birth_pos_x <= 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElement, "pos_y", m_other_cfg.birth_pos_y) || m_other_cfg.birth_pos_y <= 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(dataElement, "fb_free_times_limit", m_other_cfg.fb_free_times_limit) || m_other_cfg.fb_free_times_limit <= 0)
	{
		return -6;
	}

	if (!GetSubNodeValue(dataElement, "fb_buy_times_limit", m_other_cfg.fb_buy_times_limit) || m_other_cfg.fb_buy_times_limit < 0)
	{
		return -7;
	}

	if (!GetSubNodeValue(dataElement, "fb_buy_times_gold_cost", m_other_cfg.fb_buy_times_gold_cost) || m_other_cfg.fb_buy_times_gold_cost <= 0)
	{
		return -8;
	}

	if (!GetSubNodeValue(dataElement, "divorce_limit_days", m_other_cfg.divorce_limit_days) || m_other_cfg.divorce_limit_days < 0)
	{
		return -9;
	}

	if (!GetSubNodeValue(dataElement, "remarry_limit_days", m_other_cfg.remarry_limit_days) || m_other_cfg.remarry_limit_days < 0)
	{
		return -10;
	}

	if (!GetSubNodeValue(dataElement, "divorce_limit_second", m_other_cfg.divorce_limit_second) || m_other_cfg.divorce_limit_second < 0)
	{
		return -1000;
	}

	if (!GetSubNodeValue(dataElement, "divorce_coin_cost", m_other_cfg.divorce_coin_cost) || m_other_cfg.divorce_coin_cost <= 0)
	{
		return -11;
	}

	if (!GetSubNodeValue(dataElement, "divorce_qingyuan_dec", m_other_cfg.divorce_qingyuan_dec) || m_other_cfg.divorce_qingyuan_dec <= 0)
	{
		return -13;
	}

	if (!GetSubNodeValue(dataElement, "divorce_intimacy_dec", m_other_cfg.divorce_intimacy_dec) || m_other_cfg.divorce_intimacy_dec < 0)
	{
		return -14;
	}

	if (!GetSubNodeValue(dataElement, "couple_halo_trigger_distance", m_other_cfg.couple_halo_trigger) || m_other_cfg.couple_halo_trigger <= 0)
	{
		return -15;
	}

	TiXmlElement *itemelement = dataElement->FirstChildElement("hunjie_item");
	ItemID itemid = 0;
	if (NULL != itemelement && GetSubNodeValue(itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid))
	{
		if(!m_other_cfg.hunjie_item.ReadConfig(itemelement))
		{
			return -16;
		}
	}
	else
	{
		return -17;
	}

	itemelement = dataElement->FirstChildElement("bind_gold_hy_reward_item");
	itemid = 0;
	if (NULL != itemelement && GetSubNodeValue(itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid))
	{
		if (!m_other_cfg.bind_gold_hy_reward_item.ReadConfig(itemelement))
		{
			return -18;
		}
	}
	else
	{
		return -19;
	}
	
	itemelement = dataElement->FirstChildElement("gold_hy_reward_item");
	itemid = 0;
	if (NULL != itemelement && GetSubNodeValue(itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid))
	{
		if (!m_other_cfg.gold_hy_reward_item.ReadConfig(itemelement))
		{
			return -20;
		}
	}
	else
	{
		return -21;
	}

	if (!GetSubNodeValue(dataElement, "open_times", m_other_cfg.open_times) || m_other_cfg.open_times <= 0)
	{
		return -22;
	}
	
	itemelement = dataElement->FirstChildElement("lovecontract_title_boy");
	itemid = 0;
	if (NULL != itemelement && GetSubNodeValue(itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid))
	{
		if (!m_other_cfg.lovecontract_title_boy.ReadConfig(itemelement))
		{
			return -23;
		}
	}
	else
	{
		return -24;
	}

	itemelement = dataElement->FirstChildElement("lovecontract_title_girl");
	itemid = 0;
	if (NULL != itemelement && GetSubNodeValue(itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid))
	{
		if (!m_other_cfg.lovecontract_title_girl.ReadConfig(itemelement))
		{
			return -25;
		}
	}
	else
	{
		return -26;
	}

	if (!GetSubNodeValue(dataElement, "lovecontract_price", m_other_cfg.lovecontract_price) || m_other_cfg.lovecontract_price <= 0)
	{
		return -27;
	}

	itemelement = dataElement->FirstChildElement("marry_zhufu_fetch_item");
	itemid = 0;
	if (NULL != itemelement && GetSubNodeValue(itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid))
	{
		if (!m_other_cfg.marry_zhufu_fetch_item.ReadConfig(itemelement))
		{
			return -28;
		}
	}
	else
	{
		return -29;
	}

	itemelement = dataElement->FirstChildElement("marry_songhua_fetch_item");
	itemid = 0;
	if (NULL != itemelement && GetSubNodeValue(itemelement, "item_id", itemid) && NULL != ITEMPOOL->GetItem(itemid))
	{
		if (!m_other_cfg.marry_songhua_fetch_item.ReadConfig(itemelement))
		{
			return -30;
		}
	}
	else
	{
		return -32;
	}

	if (!GetSubNodeValue(dataElement, "marry_songhua_consume_glod", m_other_cfg.marry_songhua_consume_glod) || m_other_cfg.marry_songhua_consume_glod <= 0)
	{
		return -33;
	}

	if (!GetSubNodeValue(dataElement, "marry_songhua_fetch_meili", m_other_cfg.marry_songhua_fetch_meili) || m_other_cfg.marry_songhua_fetch_meili <= 0)
	{
		return -34;
	}

	if (!GetSubNodeValue(dataElement, "equip_add_per", m_other_cfg.equip_add_per) || m_other_cfg.equip_add_per < 0)
	{
		return -35;
	}

	if (!GetSubNodeValue(dataElement, "question_count", m_other_cfg.question_num) || m_other_cfg.question_num < 0)
	{
		return -38;
	}

	if (!GetSubNodeValue(dataElement, "question_right_answer_score", m_other_cfg.question_right_answer_score) || m_other_cfg.question_right_answer_score < 0)
	{
		return -39;
	}

	if (!GetSubNodeValue(dataElement, "question_right_answer_exp", m_other_cfg.question_right_answer_exp) || m_other_cfg.question_right_answer_exp < 0)
	{
		return -40;
	}

	if (!GetSubNodeValue(dataElement, "question_right_answer_coin", m_other_cfg.question_right_answer_coin) || m_other_cfg.question_right_answer_coin < 0)
	{
		return -41;
	}

	if (!GetSubNodeValue(dataElement, "question_wrong_answer_score", m_other_cfg.question_wrong_answer_score) || m_other_cfg.question_wrong_answer_score < 0)
	{
		return -42;
	}

	if (!GetSubNodeValue(dataElement, "question_wrong_answer_exp", m_other_cfg.question_wrong_answer_exp) || m_other_cfg.question_wrong_answer_exp < 0)
	{
		return -43;
	}

	if (!GetSubNodeValue(dataElement, "question_wrong_answer_coin", m_other_cfg.question_wrong_answer_coin) || m_other_cfg.question_wrong_answer_coin < 0)
	{
		return -44;
	}

	if (!GetSubNodeValue(dataElement, "love_contrace_remind_times", m_other_cfg.remind_times) || m_other_cfg.remind_times <= 0)
	{
		return -45;
	}

	if (!GetSubNodeValue(dataElement, "other_halo_add_per", m_other_cfg.other_halo_add_per) || m_other_cfg.other_halo_add_per < 0)
	{
		return -46;
	}

	return 0;
}

int QingyuanConfig::InitLoveContractReward(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while(NULL != dataElement)
	{
		QingyuanLoveContractReward reward_cfg;

		if (!GetSubNodeValue(dataElement, "day", reward_cfg.day) || reward_cfg.day < 0)
		{
			return -1;
		}
		
		int item_count = ItemConfigData::ReadConfigList(dataElement, "reward_item", reward_cfg.reward_item_list, MAX_ATTACHMENT_ITEM_NUM);
		if (item_count < 0)
		{
			return -100 + item_count;
		}

		if (!GetSubNodeValue(dataElement, "return_bind_gold", reward_cfg.return_bind_gold) || reward_cfg.return_bind_gold <= 0)
		{
			return -6;
		}

		m_love_contract_reward_vec.push_back(reward_cfg);
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int QingyuanConfig::InitPhqRandomPos(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int count = 0;
	while (NULL != dataElement)
	{
		Posi pos;

		if (!GetSubNodeValue(dataElement, "pos_x", pos.x) || pos.x < 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", pos.y) || pos.y < 0)
		{
			return -2;
		}

		++count;
		m_phq_random_pos_vec.push_back(pos);
		dataElement = dataElement->NextSiblingElement();
	}

	if (count < m_hunyan_activity_cfg.paohuaqiu_num)
	{
		return -3;
	}

	return 0;
}


int QingyuanConfig::InitHongbaoRandomPos(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int count = 0;
	while (NULL != dataElement)
	{
		Posi pos;

		if (!GetSubNodeValue(dataElement, "pos_x", pos.x) || pos.x < 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", pos.y) || pos.y < 0)
		{
			return -2;
		}

		++count;
		m_hongbao_random_pos_vec.push_back(pos);
		dataElement = dataElement->NextSiblingElement();
	}

	if (count < m_hunyan_cfg.give_hongbao_num)
	{
		return -3;
	}

	return 0;
}

int QingyuanConfig::InitCoupleHaloLevelConfig(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	memset(m_couple_halo_level_cfg_list, 0, sizeof(m_couple_halo_level_cfg_list));
	int last_halo_type = -1;
	while (NULL != data_element)
	{
		int halo_type = -1;
		int halo_level = -1;
		if (!GetSubNodeValue(data_element, "halo_type", halo_type) || halo_type < 0 || halo_type >= QINGYUAN_COUPLE_HALO_MAX_TYPE)
		{
			return -1;
		}

		if (last_halo_type != halo_type && (last_halo_type + 1) != halo_type)
		{
			return -1000;
		}

		last_halo_type = halo_type;

		if (!GetSubNodeValue(data_element, "level", halo_level) || halo_level < 0 || halo_level > QINGYUAN_COUPLE_HALO_MAX_LEVEL)
		{
			return -2;
		}

		QingyuanCoupleHaloLevelConfig &level_cfg = m_couple_halo_level_cfg_list[halo_type][halo_level];
		m_couple_halo_max_type_count = halo_type + 1;
		level_cfg.halo_type = halo_type;
		level_cfg.level = halo_level;

		if (!GetSubNodeValue(data_element, "pre_halo_type", level_cfg.pre_halo_type) || level_cfg.pre_halo_type < 0 || level_cfg.pre_halo_type >= QINGYUAN_COUPLE_HALO_MAX_TYPE || level_cfg.pre_halo_type > level_cfg.halo_type)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "pre_halo_level", level_cfg.pre_halo_level) || level_cfg.pre_halo_level < 0 || level_cfg.pre_halo_level > QINGYUAN_COUPLE_HALO_MAX_LEVEL)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "stuff_id", level_cfg.stuff_id_man) || NULL == ITEMPOOL->GetItem(level_cfg.stuff_id_man))
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "stuff_id_woman", level_cfg.stuff_id_woman) || NULL == ITEMPOOL->GetItem(level_cfg.stuff_id_woman))
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "stuff_count", level_cfg.stuff_count) || level_cfg.stuff_count <= 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "is_active_image", level_cfg.is_active_image) || level_cfg.is_active_image < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "maxhp", level_cfg.maxhp) || level_cfg.maxhp < 0)
		{
			return -101;
		}

		if (!GetSubNodeValue(data_element, "gongji", level_cfg.gongji) || level_cfg.gongji < 0)
		{
			return -102;
		}

		if (!GetSubNodeValue(data_element, "fangyu", level_cfg.fangyu) || level_cfg.fangyu < 0)
		{
			return -103;
		}

		if (!GetSubNodeValue(data_element, "mingzhong", level_cfg.mingzhong) || level_cfg.mingzhong < 0)
		{
			return -104;
		}

		if (!GetSubNodeValue(data_element, "shanbi", level_cfg.shanbi) || level_cfg.shanbi < 0)
		{
			return -105;
		}

		if (!GetSubNodeValue(data_element, "baoji", level_cfg.baoji) || level_cfg.baoji < 0)
		{
			return -106;
		}

		if (!GetSubNodeValue(data_element, "jianren", level_cfg.jianren) || level_cfg.jianren < 0)
		{
			return -107;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

const QingyuanLoveContractReward * QingyuanConfig::GetLoveContractReward(int day_num)
{
	if (day_num < 0 || day_num >= static_cast<int>(m_love_contract_reward_vec.size()))
	{
		return NULL;
	}

	if (m_love_contract_reward_vec[day_num].day == day_num)
	{
		return &m_love_contract_reward_vec[day_num];
	}
	
	return NULL;	
}

const std::vector<Posi> & QingyuanConfig::GetQingyuanPhqRandomVec()
{
	if (!m_phq_random_pos_vec.empty())
	{
		std::random_shuffle(m_phq_random_pos_vec.begin(), m_phq_random_pos_vec.end());
	}

	return m_phq_random_pos_vec;
}

const std::vector<Posi> & QingyuanConfig::GetQingyuanHongbaoRandomVec()
{
	if (!m_hongbao_random_pos_vec.empty())
	{
		std::random_shuffle(m_hongbao_random_pos_vec.begin(), m_hongbao_random_pos_vec.end());
	}

	return m_hongbao_random_pos_vec;
}

int QingyuanConfig::InitMarryConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_marry_cfg.cfg_count = 0;

	while (NULL != dataElement)
	{
		if (m_marry_cfg.cfg_count >= QingyuanMarryConfig::CONFIG_ITEM_MAX_COUNT)
		{
			return -1;
		}

		QingyuanMarryConfig::ConfigItem &marry_cfg = m_marry_cfg.cfg_list[m_marry_cfg.cfg_count];

		if (!GetSubNodeValue(dataElement, "marry_type", marry_cfg.marry_type) || marry_cfg.marry_type < 0 || marry_cfg.marry_type != m_marry_cfg.cfg_count)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "need_coin", marry_cfg.need_coin) || marry_cfg.need_coin < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "need_gold", marry_cfg.need_gold) || marry_cfg.need_gold < 0)
		{
			return -4;
		}

		TiXmlElement *reward_item_list_element = dataElement->FirstChildElement("reward_item_list");
		if (NULL == reward_item_list_element)
		{
			return -6;
		}

		TiXmlElement *reward_item_element = reward_item_list_element->FirstChildElement("reward_item");
		if (NULL == reward_item_element)
		{
			return -7;
		}

		marry_cfg.reward_item_count = 0;
		while(NULL != reward_item_element)
		{
			if (marry_cfg.reward_item_count >= MAX_ATTACHMENT_ITEM_NUM)
			{
				return -8;
			}

			if (!marry_cfg.reward_item_list[marry_cfg.reward_item_count].ReadConfig(reward_item_element))
			{
				return -9;
			}

			++ marry_cfg.reward_item_count;
			reward_item_element = reward_item_element->NextSiblingElement();
		}

		++ m_marry_cfg.cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int QingyuanConfig::InitMonsterWaveConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_fb_monster_wave_cfg.cfg_count = 0;
	while(NULL != dataElement)
	{
		if (m_fb_monster_wave_cfg.cfg_count >= QingyuanFBMonsterWavesConfig::CONFIG_ITEM_MAX_COUNT)
		{
			return -1;
		}
		
		QingyuanFBMonsterWavesConfig::ConfigItem &waves_cfg = m_fb_monster_wave_cfg.cfg_list[m_fb_monster_wave_cfg.cfg_count];

		if (!GetSubNodeValue(dataElement, "monster_num", waves_cfg.monster_num) || waves_cfg.monster_num < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "boss_id", waves_cfg.boss_id) || waves_cfg.boss_id < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "boss_num", waves_cfg.boss_num) || waves_cfg.boss_num < 0)
		{
			return -4;
		}
		
		
		if (!GetSubNodeValue(dataElement, "waves_num", waves_cfg.waves_num) || waves_cfg.waves_num != m_fb_monster_wave_cfg.cfg_count)
		{
			return -5;
		}

		UInt16 monster_id = 0;
		if (!GetSubNodeValue(dataElement, "monster_id", monster_id) || !MONSTERPOOL->IsMonsterExist(monster_id))
		{
			return -6;
		}
		waves_cfg.monster_id = monster_id;

		++ m_fb_monster_wave_cfg.cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int QingyuanConfig::InitMonsterPosConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_fb_monster_pos_cfg.cfg_count = 0;
	while(NULL != dataElement)
	{
		if (m_fb_monster_pos_cfg.cfg_count >= QingyuanFBMonsterPosConfig::CONFIG_ITEM_MAX_COUNT)
		{
			return -1;
		}

		Posi &pos_cfg = m_fb_monster_pos_cfg.cfg_list[m_fb_monster_pos_cfg.cfg_count];

		if (!GetSubNodeValue(dataElement, "pos_x", pos_cfg.x) || pos_cfg.x <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", pos_cfg.y) || pos_cfg.y <= 0)
		{
			return -3;
		}

		++ m_fb_monster_pos_cfg.cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int QingyuanConfig::InitHunyanConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	if (!GetSubNodeValue(dataElement, "hunyan_scene_id", m_hunyan_cfg.hunyan_scene_id) || m_hunyan_cfg.hunyan_scene_id <= 0)
	{
		return -1;
	}
	CheckResourceCenter::Instance().GetSceneCheck()->Add(m_hunyan_cfg.hunyan_scene_id);

	if (!GetSubNodeValue(dataElement, "pos_x", m_hunyan_cfg.hunyan_birth_pos_x) || m_hunyan_cfg.hunyan_birth_pos_x <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "pos_y", m_hunyan_cfg.hunyan_birth_pos_y) || m_hunyan_cfg.hunyan_birth_pos_y <= 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement, "standby_s", m_hunyan_cfg.standby_s) || m_hunyan_cfg.standby_s <= 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElement, "start_s", m_hunyan_cfg.start_s) || m_hunyan_cfg.start_s <= 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(dataElement, "free_fahongbao_num", m_hunyan_cfg.free_fahongbao_num) || m_hunyan_cfg.free_fahongbao_num < 0)
	{
		return -7;
	}

	if (!GetSubNodeValue(dataElement, "buy_hongbao_gold", m_hunyan_cfg.buy_hongbao_gold) || m_hunyan_cfg.buy_hongbao_gold <= 0)
	{
		return -8;
	}

	if (!GetSubNodeValue(dataElement, "buy_max_hongbao", m_hunyan_cfg.buy_max_hongbao) || m_hunyan_cfg.buy_max_hongbao <= 0)
	{
		return -9;
	}

	if (!GetSubNodeValue(dataElement, "hongbao_gather_id", m_hunyan_cfg.hongbao_gather_id) || m_hunyan_cfg.hongbao_gather_id <= 0)
	{
		return -10;
	}

	if (!GetSubNodeValue(dataElement, "hongbao_pos_x", m_hunyan_cfg.hongbao_pos.x) || m_hunyan_cfg.hongbao_pos.x <= 0)
	{
		return -11;
	}

	if (!GetSubNodeValue(dataElement, "hongbao_pos_y", m_hunyan_cfg.hongbao_pos.y) || m_hunyan_cfg.hongbao_pos.y <= 0)
	{
		return -11;
	}

	if (!GetSubNodeValue(dataElement, "give_hongbao_num", m_hunyan_cfg.give_hongbao_num) || m_hunyan_cfg.give_hongbao_num <= 0)
	{
		return -12;
	}

	if (!GetSubNodeValue(dataElement, "random_hongbao_dis", m_hunyan_cfg.random_hongbao_dis) || m_hunyan_cfg.random_hongbao_dis <= 0)
	{
		return -13;
	}

	if (!GetSubNodeValue(dataElement, "free_yanhua_num", m_hunyan_cfg.free_yanhua_num) || m_hunyan_cfg.free_yanhua_num <= 0)
	{
		return -14;
	}

	if (!GetSubNodeValue(dataElement, "buy_yanhua_gold", m_hunyan_cfg.buy_yanhua_gold) || m_hunyan_cfg.buy_yanhua_gold <= 0)
	{
		return -15;
	}

	if (!GetSubNodeValue(dataElement, "gather_id", m_hunyan_cfg.gathar_id) || m_hunyan_cfg.gathar_id <= 0)
	{
		return -20;
	}

	if (!GetSubNodeValue(dataElement, "gather_max", m_hunyan_cfg.diamonds_hy_gather_max) || m_hunyan_cfg.diamonds_hy_gather_max <= 0)
	{
		return -21;
	}

	if (!GetSubNodeValue(dataElement, "bind_gold_gather_max", m_hunyan_cfg.bind_diamonds_hy_gather_max) || m_hunyan_cfg.bind_diamonds_hy_gather_max <= 0)
	{
		return -22;
	}

	if (!GetSubNodeValue(dataElement, "fahongbao_feedback", m_hunyan_cfg.hongbao_feedback) || m_hunyan_cfg.hongbao_feedback < 0)
	{
		return -23;
	}

	if (!GetSubNodeValue(dataElement, "hongbao_reward_bind_gold", m_hunyan_cfg.hongbao_reward_bind_gold) || m_hunyan_cfg.hongbao_reward_bind_gold <= 0)
	{
		return -24;
	}

	if (!GetSubNodeValue(dataElement, "jiuxi_gather_time", m_hunyan_cfg.jiuxi_gather_time) || m_hunyan_cfg.jiuxi_gather_time <= 0)
	{
		return -25;
	}

	if (!GetSubNodeValue(dataElement, "huaqiu_gather_time", m_hunyan_cfg.paohuaqiu_gather_time) || m_hunyan_cfg.paohuaqiu_gather_time <= 0)
	{
		return -26;
	}

	if (!GetSubNodeValue(dataElement, "hongbao_gather_time", m_hunyan_cfg.hongbao_gather_time) || m_hunyan_cfg.hongbao_gather_time <= 0)
	{
		return -27;
	}

	if (!GetSubNodeValue(dataElement, "answer_rank_reward_times", m_hunyan_cfg.answer_question_rank_reward_times) || m_hunyan_cfg.answer_question_rank_reward_times <= 0)
	{
		return -28;
	}

	return 0;
}

int QingyuanConfig::InitEquipUpLevelConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	ItemID last_equip_id = 0;
	short last_star = 0;
	//int last_max_exp = 0;

	while(NULL != dataElement)
	{
		ItemID equip_id;
		short star;

		if (!GetSubNodeValue(dataElement, "equip_id", equip_id) || NULL == ITEMPOOL->GetItem(equip_id) || (last_equip_id != 0 && equip_id - last_equip_id != 1))
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "star", star) || star <= 0 || star > QINGYUAN_EQUIP_MAX_STAR || star - last_star != 1)
		{
			return -2;
		}
		last_star = star;
		m_equip_max_id = equip_id;

		if (m_equip_uplevel_map.end() == m_equip_uplevel_map.find(equip_id))
		{
			EquipUpLevelConfig uplevel_cfg;
			m_equip_uplevel_map[equip_id] = uplevel_cfg;
		}

		std::map<ItemID, EquipUpLevelConfig>::iterator iter = m_equip_uplevel_map.find(equip_id);
		EquipUpLevelConfig::EquipStarItemConfig *star_cfg = &iter->second.star_cfg_list[star];

		if (QINGYUAN_EQUIP_MAX_STAR == star)
		{
			last_equip_id = equip_id;
			last_star = 0;
		}

		star_cfg->equip_id = equip_id;
		star_cfg->star = star;

		if (!GetSubNodeValue(dataElement, "exp", star_cfg->max_exp) || star_cfg->max_exp <= 0)
		{
			return -10;
		}
		//last_max_exp = star_cfg->max_exp; 

		if (!GetSubNodeValue(dataElement, "baoji_rate", star_cfg->baoji_rate) || star_cfg->baoji_rate < 0 || star_cfg->baoji_rate > 100)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "gongji", star_cfg->gongji) || star_cfg->gongji < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", star_cfg->fangyu) || star_cfg->fangyu < 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(dataElement, "maxhp", star_cfg->maxhp) || star_cfg->maxhp < 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", star_cfg->mingzhong) || star_cfg->mingzhong < 0)
		{
			return -15;
		}

		if (!GetSubNodeValue(dataElement, "shanbi", star_cfg->shanbi) || star_cfg->shanbi < 0)
		{
			return -16;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int QingyuanConfig::InitEquipUpLevelStuffConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while(NULL != dataElement)
	{
		ItemID stuff_id;

		if (!GetSubNodeValue(dataElement, "stuff_id", stuff_id) || NULL == ITEMPOOL->GetItem(stuff_id))
		{
			return -1;
		}
		

		if (m_equip_uplevel_stuff_map.end() == m_equip_uplevel_stuff_map.find(stuff_id))
		{
			EquipUpLevelStuffConfig stuff_cfg;
			m_equip_uplevel_stuff_map[stuff_id] = stuff_cfg;
		}

		std::map<ItemID, EquipUpLevelStuffConfig>::iterator iter = m_equip_uplevel_stuff_map.find(stuff_id);
		EquipUpLevelStuffConfig *stuff_cfg = &iter->second;
		stuff_cfg->stuff_id = stuff_id;

		if (!GetSubNodeValue(dataElement, "add_exp", stuff_cfg->add_exp) || stuff_cfg->add_exp <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "add_baoji_exp", stuff_cfg->add_baoji_exp))
		{
			return -4;
		}

		dataElement = dataElement->NextSiblingElement();
	}
	
	return 0;
}

int QingyuanConfig::InitEquipUpLevelGoldConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_max_times = 0;
	int last_gold = 0;

	while(NULL != dataElement)
	{
		int times_min = 0;
		int times_max = 0;

		if (!GetSubNodeValue(dataElement, "times_min", times_min) ||  (last_max_times != 0 && times_min - last_max_times != 1))
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "times_max", times_max) ||  (times_max <= times_min))
		{
			return -2;
		}
		last_max_times = times_max;

		EquipUpLevelGoldConfig &gold_cfg = m_equip_uplevel_gold_map[times_min];
		gold_cfg.times_min = times_min;
		gold_cfg.times_max = times_max;

		if (!GetSubNodeValue(dataElement, "gold", gold_cfg.cost_gold) || gold_cfg.cost_gold < last_gold)
		{
			return -3;
		}
		last_gold = gold_cfg.cost_gold;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int QingyuanConfig::InitQingyuanCardConfig(TiXmlElement *RootElement)
{
// 	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
// 	if (NULL == dataElement)
// 	{
// 		return -10000;
// 	}
// 
// 	m_qingyuan_card_max_id = -1;
// 	
// 	while(NULL != dataElement)
// 	{
// 		int card_id = 0;
// 		if (!GetSubNodeValue(dataElement, "card_id", card_id) || card_id < m_qingyuan_card_max_id)
// 		{
// 			return -1;
// 		}
// 		
// 		if (card_id < 0 || card_id > QINGYUAN_CARD_MAX_ID)
// 		{
// 			return -2;
// 		}
// 
// 		m_qingyuan_card_max_id = card_id;
// 
// 		QingyuanCardConfig &card_cfg = m_qingyuan_card_cfglist[card_id];
// 		card_cfg.card_id = card_id;
// 
// 		int card_level;
// 		if (!GetSubNodeValue(dataElement, "card_level", card_level) || card_level != card_cfg.card_max_level + 1)
// 		{
// 			return -3;
// 		}
// 
// 		if (card_level < 0 || card_level > QINGYUAN_CARD_MAX_LEVEL)
// 		{
// 			return -4;
// 		}
// 		card_cfg.card_max_level = card_level;
// 
// 		QingyuanCardConfig::ConfigItem &sub_cfg = card_cfg.card_level_cfglist[card_level];
// 
// 		sub_cfg.card_id = card_id;
// 		sub_cfg.card_level = card_level;
// 
// 		if (!GetSubNodeValue(dataElement, "need_role_level", sub_cfg.need_role_level) || sub_cfg.need_role_level <= 0)
// 		{
// 			return -5;
// 		}
// 
// 		if (!GetSubNodeValue(dataElement, "comsume_item_id_1", sub_cfg.comsume_item_id_1) || NULL == ITEMPOOL->GetItem(sub_cfg.comsume_item_id_1))
// 		{
// 			return -6;
// 		}
// 		
// 		if (!GetSubNodeValue(dataElement, "comsume_item_num_1", sub_cfg.comsume_item_num_1) || sub_cfg.comsume_item_num_1 <= 0)
// 		{
// 			return -7;
// 		}
// 
// 		{
// 			GetSubNodeValue(dataElement, "comsume_item_id_2", sub_cfg.comsume_item_id_2);
// 			GetSubNodeValue(dataElement, "comsume_item_num_2", sub_cfg.comsume_item_num_2);
// 
// 			if (sub_cfg.comsume_item_num_2 > 0)
// 			{
// 				if (NULL == ITEMPOOL->GetItem(sub_cfg.comsume_item_id_2))
// 				{
// 					return -8;
// 				}
// 			}
// 			else
// 			{
// 				sub_cfg.comsume_item_id_2 = 0;
// 				sub_cfg.comsume_item_num_2 = 0;
// 			}
// 		}
// 
// 		{
// 			GetSubNodeValue(dataElement, "comsume_item_id_3", sub_cfg.comsume_item_id_3);
// 			GetSubNodeValue(dataElement, "comsume_item_num_3", sub_cfg.comsume_item_num_3);
// 
// 			if (sub_cfg.comsume_item_num_3 > 0)
// 			{
// 				if (NULL == ITEMPOOL->GetItem(sub_cfg.comsume_item_id_3))
// 				{
// 					return -9;
// 				}
// 			}
// 			else
// 			{
// 				sub_cfg.comsume_item_id_3 = 0;
// 				sub_cfg.comsume_item_num_3 = 0;
// 			}
// 		}
// 		
// 		if (!GetSubNodeValue(dataElement, "gongji", sub_cfg.gongji) || sub_cfg.gongji < 0)
// 		{
// 			return -100;
// 		}
// 
// 		if (!GetSubNodeValue(dataElement, "fangyu", sub_cfg.fangyu) || sub_cfg.fangyu < 0)
// 		{
// 			return -101;
// 		}
// 
// 		if (!GetSubNodeValue(dataElement, "maxhp", sub_cfg.maxhp) || sub_cfg.maxhp < 0)
// 		{
// 			return -102;
// 		}
// 
// 		dataElement = dataElement->NextSiblingElement();
// 	}

	return 0;
}


int QingyuanConfig::InitHunyanGatherConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_hunyan_gather_cfg.pos_count = 0;

	while(NULL != dataElement)
	{
		if (m_hunyan_gather_cfg.pos_count >= HunyanGatherPos::GATHER_MAX_COUNT_HAOHUA)
		{
			return -20000;
		}

		Posi &pos = m_hunyan_gather_cfg.pos_list[m_hunyan_gather_cfg.pos_count];

		if (!GetSubNodeValue(dataElement, "pos_x", pos.x) || pos.x <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", pos.y) || pos.y <= 0)
		{
			return -2;
		}

		++ m_hunyan_gather_cfg.pos_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}


const QingyuanMarryConfig::ConfigItem * QingyuanConfig::GetMarryCfg(int marry_type)
{
	if (marry_type >= 0 && marry_type < m_marry_cfg.cfg_count && marry_type < QingyuanMarryConfig::CONFIG_ITEM_MAX_COUNT)
	{
		return &m_marry_cfg.cfg_list[marry_type];
	}

	return NULL;
}

const QingyuanCardConfig * QingyuanConfig::GetCardCfg(int card_id)
{
	if (card_id >= 0 || card_id <= m_qingyuan_card_max_id)
	{
		return &m_qingyuan_card_cfglist[card_id];
	}

	return NULL;
}

const QingyuanCardConfig::ConfigItem * QingyuanCardConfig::GetCardItemCfg(int card_level) const
{
	if (card_level >= 0 || card_level <= card_max_level)
	{
		return &card_level_cfglist[card_level];
	}

	return NULL;
}

int QingyuanConfig::GetMaxWaveCount()
{
	return m_fb_monster_wave_cfg.cfg_count;
}

int QingyuanConfig::GetMonsterIDByWaveIndex(int index)
{
	if (index >= 0 && index < m_fb_monster_wave_cfg.cfg_count && index < QingyuanFBMonsterWavesConfig::CONFIG_ITEM_MAX_COUNT)
	{
		return m_fb_monster_wave_cfg.cfg_list[index].monster_id;
	}

	return 0;
}

const EquipUpLevelConfig::EquipStarItemConfig *QingyuanConfig::GetEquipStarCfg(ItemID item_id, short star)
{
	if (item_id < 0 || star < 0 || star > QINGYUAN_EQUIP_MAX_STAR)
	{
		return NULL;
	}

	std::map<ItemID, EquipUpLevelConfig>::const_iterator iter = m_equip_uplevel_map.find(item_id);
	if (m_equip_uplevel_map.end() == iter)
	{
		return NULL;
	}

	return &iter->second.star_cfg_list[star];
}

const EquipUpLevelConfig::EquipStarItemConfig *QingyuanConfig::GetNextEquipStarCfg(ItemID item_id, short star)
{
	if (item_id < 0 || star < 0 || star > QINGYUAN_EQUIP_MAX_STAR) 
	{
		return NULL;
	}

	if (star == QINGYUAN_EQUIP_MAX_STAR)
	{
		return this->GetEquipStarCfg(item_id + 1, 1);
	}
	else
	{
		return this->GetEquipStarCfg(item_id, star);
	}
}

void QingyuanConfig::GetEquipUpLevelStuffAddExp(ItemID item_id, int *exp, bool is_baoji)
{
	if (NULL == exp)
	{
		return;
	}

	std::map<ItemID, EquipUpLevelStuffConfig>::const_iterator iter = m_equip_uplevel_stuff_map.find(item_id);
	if(m_equip_uplevel_stuff_map.end() == iter)
	{
		return;
	}

	int per_exp = is_baoji ? iter->second.add_baoji_exp : iter->second.add_exp;
	*exp += per_exp;
}

void QingyuanConfig::GetEquipUpLevelCostGold(int times, int *cost_gold)
{
	if (times < 0 || NULL == cost_gold)
	{
		return;
	}

	std::map<int, EquipUpLevelGoldConfig>::const_iterator iter;
	for (iter = m_equip_uplevel_gold_map.begin(); iter != m_equip_uplevel_gold_map.end(); ++ iter)
	{
		if (times >= iter->second.times_min && times <= iter->second.times_max)
		{
			*cost_gold = iter->second.cost_gold;
			break;
		}
	}
}

const bool QingyuanConfig::SetHunJieInitLevel(ItemGridData *item_grid_data)
{
	if (NULL == item_grid_data) return false;

	const Equipment* equip_item = (const Equipment *)ITEMPOOL->GetItem(item_grid_data->item_id);
	if (NULL == equip_item || ItemBase::I_TYPE_EQUIPMENT != equip_item->GetItemType())
	{
		return false;
	}

	if (Equipment::E_TYPE_SPECIAL_HUNJIE != equip_item->GetEquipType())
	{
		return false;
	}
	EquipmentParam *equip_param = (EquipmentParam *)item_grid_data->param;
	equip_param->star_level = 1;

	return true;
}

const QingyuanCoupleHaloLevelConfig * QingyuanConfig::GetQingyuanCoupleHaloLevelCfg(int halo_type, int level)
{
	if (halo_type < 0 || halo_type >= QINGYUAN_COUPLE_HALO_MAX_TYPE) return NULL;

	if (level < 0 || level > QINGYUAN_COUPLE_HALO_MAX_LEVEL) return NULL;

	QingyuanCoupleHaloLevelConfig &cfg = m_couple_halo_level_cfg_list[halo_type][level];
	if (cfg.halo_type != halo_type || cfg.level != level) return NULL;

	return &cfg;
}

const QingyuanHunliTypeConfig * QingyuanConfig::GetQingyuanHunliTypeConfig(int hunli_type)
{
	if (hunli_type < 0 || hunli_type >= m_hunli_type_cfg_list_count)
	{
		return NULL;
	}
	return &m_hunli_type_cfg_list[hunli_type];
}

int QingyuanConfig::InitBlessRewardConfig(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10001;
	}

	QingyuanBlessRewardConfig &reward_cfg = m_bless_reward_cfg;
	while (NULL != data_element)
	{
		TiXmlElement *reward_item_element = data_element->FirstChildElement("reward_item");
		if (NULL == reward_item_element)
		{
			return -1;
		}

		if (!reward_cfg.reward_item.ReadConfig(reward_item_element))
		{
			return -2;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int QingyuanConfig::initBlessPriceGoldConfig(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10001;
	}

	int &price_cfg = m_bless_price_gold;
	while (NULL != data_element)
	{
		
		if (!GetSubNodeValue(data_element, "bless_price_gold", price_cfg) || price_cfg <= 0)
		{
			return -1;
		}
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int QingyuanConfig::initHunyanActiviryConfig(TiXmlElement *RootElement)
{	
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10009;
	}

	if (!GetSubNodeValue(dataElement, "paohuaqiu_num", m_hunyan_activity_cfg.paohuaqiu_num) || m_hunyan_activity_cfg.paohuaqiu_num <= 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "paohuaqiu_cd_s", m_hunyan_activity_cfg.paohuaqiu_cd_s) || m_hunyan_activity_cfg.paohuaqiu_cd_s <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "phq_gather_max_count", m_hunyan_activity_cfg.phq_gather_max_count) || m_hunyan_activity_cfg.phq_gather_max_count <= 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement, "phq_reward_diamonds", m_hunyan_activity_cfg.phq_reward_diamonds) || m_other_cfg.birth_pos_x < 0)
	{
		return -4;
	}

	TiXmlElement *reward_item_element = dataElement->FirstChildElement("phq_reward_item");
	if (NULL == reward_item_element)
	{
		return -100;
	}

	if (!m_hunyan_activity_cfg.gather_hq_reward_item.ReadConfig(reward_item_element))
	{
		return -101;
	}

// 	reward_item_element = dataElement->FirstChildElement("pao_hq_reward_item");
// 	if (NULL == reward_item_element)
// 	{
// 		return -102;
// 	}
// 
// 	if (!m_hunyan_activity_cfg.pao_hq_reward_item.ReadConfig(reward_item_element))
// 	{
// 		return -103;
// 	}

	if (!GetSubNodeValue(dataElement, "per_day_saxianhua_count", m_hunyan_activity_cfg.per_day_saxianhua_count) || m_hunyan_activity_cfg.per_day_saxianhua_count <= 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(dataElement, "saxianhua_count", m_hunyan_activity_cfg.saxianhua_count) || m_hunyan_activity_cfg.saxianhua_count <= 0)
	{
		return -6;
	}

	if (!GetSubNodeValue(dataElement, "saxianhua_reward_diamonds", m_hunyan_activity_cfg.saxianhua_reward_diamonds) || m_hunyan_activity_cfg.saxianhua_reward_diamonds < 0)
	{
		return -7;
	}

	if (!GetSubNodeValue(dataElement, "saxianhua_get_hunjie_stuff_per", m_hunyan_activity_cfg.saxianhua_get_hunjie_stuff_per) || m_hunyan_activity_cfg.saxianhua_get_hunjie_stuff_per < 0)
	{
		return -8;
	}

	if (!GetSubNodeValue(dataElement, "zhufu_get_diamonds", m_hunyan_activity_cfg.zhufu_get_diamonds) || m_hunyan_activity_cfg.zhufu_get_diamonds < 0)
	{
		return -9;
	}

	if (!GetSubNodeValue(dataElement, "zhufu_get_hunjie_stuff_per", m_hunyan_activity_cfg.zhufu_get_hunjie_stuff_per) || m_hunyan_activity_cfg.zhufu_get_hunjie_stuff_per < 0)
	{
		return -10;
	}

	if (!GetSubNodeValue(dataElement, "zhufu_get_hunjie_stuff_count", m_hunyan_activity_cfg.zhufu_get_hunjie_stuff_count) || m_hunyan_activity_cfg.zhufu_get_hunjie_stuff_count <= 0)
	{
		return -11;
	}

	if (!GetSubNodeValue(dataElement, "paohuaqui_gather_id", m_hunyan_activity_cfg.paohuaqui_gather_id) || m_hunyan_activity_cfg.paohuaqui_gather_id <= 0)
	{
		return -13;
	}

	if (!GetSubNodeValue(dataElement, "food_get_exp", m_hunyan_activity_cfg.food_get_exp) || m_hunyan_activity_cfg.food_get_exp < 0)
	{
		return -15;
	}

	if (!GetSubNodeValue(dataElement, "food_get_hunjie_stuf_num", m_hunyan_activity_cfg.food_get_hunjie_stuf_num) || m_hunyan_activity_cfg.food_get_hunjie_stuf_num <= 0)
	{
		return -16;
	}

	TiXmlElement *other_reward_item_element = dataElement->FirstChildElement("food_other_reward_item");
	if (NULL == other_reward_item_element)
	{
		return -102;
	}

	if (!m_hunyan_activity_cfg.food_other_reward_item.ReadConfig(other_reward_item_element))
	{
		return -103;
	}

	if (!GetSubNodeValue(dataElement, "join_yanhui_max_count", m_hunyan_activity_cfg.join_yanhui_max_count) || m_hunyan_activity_cfg.join_yanhui_max_count <= 0)
	{
		return -17;
	}

	if (!GetSubNodeValue(dataElement, "food_gather_id", m_hunyan_activity_cfg.food_gather_id) || m_hunyan_activity_cfg.food_gather_id <= 0)
	{
		return -18;
	}

	if (!GetSubNodeValue(dataElement, "random_huaqiu_dis", m_hunyan_activity_cfg.random_huaqiu_dis) || m_hunyan_activity_cfg.random_huaqiu_dis <= 0)
	{
		return -19;
	}

	if (!GetSubNodeValue(dataElement, "uplevel_stuff_id", m_hunyan_activity_cfg.uplevel_stuff_id) || m_hunyan_activity_cfg.uplevel_stuff_id <= 0)
	{
		return -20;
	}

	if (!GetSubNodeValue(dataElement, "saxainhua_get_stuff_num", m_hunyan_activity_cfg.saxainhua_get_stuff_num) || m_hunyan_activity_cfg.saxainhua_get_stuff_num < 0)
	{
		return -21;
	}

	if (!GetSubNodeValue(dataElement, "food_get_diamonds_per", m_hunyan_activity_cfg.food_get_diamonds_per) || m_hunyan_activity_cfg.food_get_diamonds_per < 0)
	{
		return -22;
	}

	if (!GetSubNodeValue(dataElement, "food_other_reward_item_per", m_hunyan_activity_cfg.food_other_reward_item_per) || m_hunyan_activity_cfg.food_other_reward_item_per < 0)
	{
		return -23;
	}

	if (!GetSubNodeValue(dataElement, "per_day_max_other_stuff_num", m_hunyan_activity_cfg.per_day_max_other_stuff_num) || m_hunyan_activity_cfg.per_day_max_other_stuff_num < 0)
	{
		return -24;
	}

	if (!GetSubNodeValue(dataElement, "per_day_max_rose_num", m_hunyan_activity_cfg.per_day_max_rose_num) || m_hunyan_activity_cfg.per_day_max_rose_num < 0)
	{
		return -25;
	}

	if (!GetSubNodeValue(dataElement, "per_day_max_stuff_num", m_hunyan_activity_cfg.per_day_max_stuff_num) || m_hunyan_activity_cfg.per_day_max_stuff_num < 0)
	{
		return -26;
	}

	if (!GetSubNodeValue(dataElement, "per_day_max_exp", m_hunyan_activity_cfg.per_day_max_exp) || m_hunyan_activity_cfg.per_day_max_exp < 0)
	{
		return -27;
	}

	if (!GetSubNodeValue(dataElement, "per_day_max_bind_diamonds", m_hunyan_activity_cfg.per_day_max_bind_diamonds) || m_hunyan_activity_cfg.per_day_max_bind_diamonds < 0)
	{
		return -28;
	}

	if (!GetSubNodeValue(dataElement, "bind_diamonds_hy_can_phq", m_hunyan_activity_cfg.bind_diamonds_hy_can_phq) || m_hunyan_activity_cfg.bind_diamonds_hy_can_phq < 0)
	{
		return -29;
	}

	if (!GetSubNodeValue(dataElement, "food_get_diamonds", m_hunyan_activity_cfg.food_get_diamonds) || m_hunyan_activity_cfg.food_get_diamonds < 0)
	{
		return -30;
	}

	if (!GetSubNodeValue(dataElement, "paohuaqiu_times", m_hunyan_activity_cfg.paohuaqiu_times) || m_hunyan_activity_cfg.paohuaqiu_times < 0)
	{
		return -31;
	}

	if (!GetSubNodeValue(dataElement, "hunyan_gather_day_max_stuff_num", m_hunyan_activity_cfg.hunyan_gather_day_max_stuff_num) || m_hunyan_activity_cfg.hunyan_gather_day_max_stuff_num < 0)
	{
		return -32;
	}

	if (!GetSubNodeValue(dataElement, "be_zhufu_get_hunjie_stuff_count", m_hunyan_activity_cfg.be_zhufu_get_hunjie_stuff_count) || m_hunyan_activity_cfg.be_zhufu_get_hunjie_stuff_count < 0)
	{
		return -33;
	}

	if (!GetSubNodeValue(dataElement, "be_zhufu_get_hunjie_stuff_limit", m_hunyan_activity_cfg.be_zhufu_get_hunjie_stuff_limit) || m_hunyan_activity_cfg.be_zhufu_get_hunjie_stuff_limit < 0)
	{
		return -34;
	}

	if (!GetSubNodeValue(dataElement, "zhufu_get_hunjie_stuff_limit", m_hunyan_activity_cfg.zhufu_get_hunjie_stuff_limit) || m_hunyan_activity_cfg.zhufu_get_hunjie_stuff_limit < 0)
	{
		return -35;
	}

	if (!GetSubNodeValue(dataElement, "paohuaqiu_pos_x", m_hunyan_activity_cfg.paohuaqiu_pos.x) || m_hunyan_activity_cfg.paohuaqiu_pos.x <= 0)
	{
		return -36;
	}

	if (!GetSubNodeValue(dataElement, "paohuaqiu_pos_y", m_hunyan_activity_cfg.paohuaqiu_pos.y) || m_hunyan_activity_cfg.paohuaqiu_pos.y <= 0)
	{
		return -37;
	}

	if (!GetSubNodeValue(dataElement, "per_day_max_chq_num", m_hunyan_activity_cfg.per_day_max_gather_huaqiu_num) || m_hunyan_activity_cfg.per_day_max_gather_huaqiu_num <= 0)
	{
		return -38;
	}

	if (!GetSubNodeValue(dataElement, "per_session_zhufu_times", m_hunyan_activity_cfg.per_session_max_bless_times) || m_hunyan_activity_cfg.per_session_max_bless_times <= 0)
	{
		return -39;
	}

	if (!GetSubNodeValue(dataElement, "guest_bless_free_times", m_hunyan_activity_cfg.guest_bless_free_times) || m_hunyan_activity_cfg.guest_bless_free_times < 0)
	{
		return -40;
	}

	if (!GetSubNodeValue(dataElement, "guest_bless_need_gold", m_hunyan_activity_cfg.guest_bless_need_gold) || m_hunyan_activity_cfg.guest_bless_free_times <= 0)
	{
		return -41;
	}

	if (!ReadItemConfig(dataElement, "guest_bless_reward_item", m_hunyan_activity_cfg.guest_bless_reward_item))
	{
		return -32;
	}

	return 0;
}

int QingyuanConfig::initFBRewardConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_fb_reward_cfg.cfg_count = 0;
	while(NULL != dataElement)
	{
		if (m_fb_reward_cfg.cfg_count >= QingyuanFBRewardConfig::CONFIG_ITEM_MAX_COUNT)
		{
			return -1;
		}

		QingyuanFBRewardConfig::ConfigItem &reward_cfg = m_fb_reward_cfg.cfg_list[m_fb_reward_cfg.cfg_count];

		if (!GetSubNodeValue(dataElement, "waves_num", reward_cfg.wave_num) || reward_cfg.wave_num <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "stuff_id", reward_cfg.stuff_id) || reward_cfg.stuff_id < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "stuff_num", reward_cfg.stuff_num) || reward_cfg.stuff_num < 0)
		{
			return -4;
		}


		if (!GetSubNodeValue(dataElement, "exp_reward", reward_cfg.exp_reward) || reward_cfg.exp_reward < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "seq", reward_cfg.seq) || reward_cfg.seq < 0 || reward_cfg.seq >= QingyuanFBRewardConfig::CONFIG_ITEM_MAX_COUNT || reward_cfg.seq != m_fb_reward_cfg.cfg_count)
		{
			return -6;
		}

		++ m_fb_reward_cfg.cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int QingyuanConfig::initFBBuffConfig(TiXmlElement *RootElement)
{

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while(NULL != dataElement)
	{
		if (!GetSubNodeValue(dataElement, "buff_gongjing_per",m_fb_buff_cfg.buff_gongjing_per) || m_fb_buff_cfg.buff_gongjing_per < 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "cost_gold", m_fb_buff_cfg.cost_gold) || m_fb_buff_cfg.cost_gold < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "continue_time_s", m_fb_buff_cfg.continue_time_s) || m_fb_buff_cfg.continue_time_s < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "add_gold_per", m_fb_buff_cfg.add_gold_per) || m_fb_buff_cfg.add_gold_per < 0)
		{
			return -4;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int QingyuanConfig::initFBBossPosConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_fb_boss_pos_cfg.pos_count = 0;
	while(NULL != dataElement)
	{
		if (m_fb_boss_pos_cfg.pos_count >= QingyuanFBBossPos::MAX_ITEM_COUNT)
		{
			return -1;
		}

		Posi &pos_cfg = m_fb_boss_pos_cfg.pos_list[m_fb_boss_pos_cfg.pos_count];

		if (!GetSubNodeValue(dataElement, "pos_x", pos_cfg.x) || pos_cfg.x <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", pos_cfg.y) || pos_cfg.y <= 0)
		{
			return -3;
		}

		++ m_fb_boss_pos_cfg.pos_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int QingyuanConfig::initHunliTypeConfig(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	m_hunli_type_cfg_list_count = 0;
	int last_hunli_type = -1;

	while (NULL != data_element)
	{
		if (m_hunli_type_cfg_list_count >= QINGYUAN_HUNLI_MAX_TYPE)
		{
			return -1001;
		}
		
		int hunli_type = -1;
		if (!GetSubNodeValue(data_element, "hunli_type", hunli_type) || hunli_type < 0 || hunli_type >= QINGYUAN_HUNLI_MAX_TYPE || hunli_type - 1 != last_hunli_type)
		{
			return -1;
		}

		last_hunli_type = hunli_type;

		QingyuanHunliTypeConfig &hunli_cfg = m_hunli_type_cfg_list[hunli_type];
		hunli_cfg.hunli_type = hunli_type;

		if (!GetSubNodeValue(data_element, "need_bind_gold", hunli_cfg.need_bind_gold) || hunli_cfg.need_bind_gold < 0)
		{
			return -2;
		}

		if(!GetSubNodeValue(data_element, "need_gold", hunli_cfg.need_gold) || hunli_cfg.need_gold < 0)
		{
			return -3;
		}

		if (0 == hunli_cfg.need_bind_gold && 0 == hunli_cfg.need_gold)
		{
			return -4;
		}

		if (0 != hunli_cfg.need_bind_gold && 0 != hunli_cfg.need_gold)
		{
			return -5;
		}

// 		if(!GetSubNodeValue(data_element, "title_id", hunli_cfg.title_id) || hunli_cfg.title_id <= 0)
// 		{
// 			return -6;
// 		}
		
		{
			TiXmlElement * item_list_element = data_element->FirstChildElement("reward_item_list");
			if (NULL == item_list_element) return -7;

			TiXmlElement * item_element = item_list_element->FirstChildElement("reward_item");
			if (NULL == item_element) return -8;
			
			int count = 0;
			while (NULL != item_element)
			{
				if (count >= MAX_ATTACHMENT_ITEM_NUM) return -9;
				
				// 可能会配空物品，所有没做检查
				hunli_cfg.reward_item_list[count].ReadConfig(item_element);

				count++;

				item_element = item_element->NextSiblingElement();
			}
		}
		
		++m_hunli_type_cfg_list_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int QingyuanConfig::InitMarryLevelConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_level = -1;
	m_marry_max_level = 0;

	while(NULL != dataElement)
	{
		int level = -1;
		if (!GetSubNodeValue(dataElement, "level", level) || level < 0 || level > QINGYUAN_MARRY_MAX_LEVEL || level != last_level + 1)
		{
			return -1;
		}

		QingyuanMarryLevelConfig &level_cfg = m_marry_level_cfg[level];
		level_cfg.level = level;
		m_marry_max_level = level;
		last_level = level;

		if (!GetSubNodeValue(dataElement, "up_level_exp", level_cfg.up_level_exp) || level_cfg.up_level_exp <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "maxhp", level_cfg.maxhp) || level_cfg.maxhp < 0) 
		{
			return -20;
		}

		if (!GetSubNodeValue(dataElement, "gongji", level_cfg.gongji) || level_cfg.gongji < 0) 
		{
			return -40;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", level_cfg.fangyu) || level_cfg.fangyu < 0) 
		{
			return -50;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", level_cfg.mingzhong) || level_cfg.mingzhong < 0) 
		{
			return -60;
		}

		if (!GetSubNodeValue(dataElement, "shanbi", level_cfg.shanbi) || level_cfg.shanbi < 0) 
		{
			return -70;
		}

		if (!GetSubNodeValue(dataElement, "baoji", level_cfg.baoji) || level_cfg.baoji < 0) 
		{
			return -80;
		}

		if (!GetSubNodeValue(dataElement, "jianren", level_cfg.jianren) || level_cfg.jianren < 0) 
		{
			return -90;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int QingyuanConfig::InitQingyuanEquipSuitConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int type = -1;
		int slot = -1;
		if (!GetSubNodeValue(dataElement, "type", type) || type < 0 || type >= QINGYUAN_EQUIPSUIT_MAX_COUNT)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "slot", slot) || slot < 0 || slot >= QINGYUAN_EQUIPSUIT_SLOT_MAX_COUNT)
		{
			return -2;
		}

		QingyuanEquipSuitConfig &suit_cfg = m_qingyuan_equip_suit_cfg[type][slot];
		suit_cfg.type = type;
		suit_cfg.slot = slot;

		if (!GetSubNodeValue(dataElement, "man_item", suit_cfg.man_item) || suit_cfg.man_item <= 0 || NULL == ITEMPOOL->GetItem(suit_cfg.man_item))
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "woman_item", suit_cfg.woman_item) || suit_cfg.woman_item <= 0 || NULL == ITEMPOOL->GetItem(suit_cfg.woman_item))
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "color_limit", suit_cfg.color_limit) || suit_cfg.color_limit <= 0 || suit_cfg.color_limit >= ItemBase::I_COLOR_MAX)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "order_limit", suit_cfg.order_limit) || suit_cfg.order_limit < 0 || suit_cfg.order_limit >= ItemPool::MAX_EQUIPMENT_ORDER)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "banlv_add_per", suit_cfg.banglv_add_per) || suit_cfg.banglv_add_per < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "maxhp", suit_cfg.maxhp) || suit_cfg.maxhp < 0)
		{
			return -20;
		}

		if (!GetSubNodeValue(dataElement, "gongji", suit_cfg.gongji) || suit_cfg.gongji < 0)
		{
			return -40;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", suit_cfg.fangyu) || suit_cfg.fangyu < 0)
		{
			return -50;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", suit_cfg.mingzhong) || suit_cfg.mingzhong < 0)
		{
			return -60;
		}

		if (!GetSubNodeValue(dataElement, "shanbi", suit_cfg.shanbi) || suit_cfg.shanbi < 0)
		{
			return -70;
		}

		if (!GetSubNodeValue(dataElement, "baoji", suit_cfg.baoji) || suit_cfg.baoji < 0)
		{
			return -80;
		}

		if (!GetSubNodeValue(dataElement, "jianren", suit_cfg.jianren) || suit_cfg.jianren < 0)
		{
			return -90;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int QingyuanConfig::InitQuestionNpcConfig(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -1000;
	}

	m_question_npc_cfg_count = 0;
	int index = 0;

	while (data_element != nullptr)
	{
		if (!GetSubNodeValue(data_element, "index", index) || index != m_question_npc_cfg_count || index >= QINGYUAN_HUNYAN_QUESTION_NPC_CFG_COUNT)
		{
			return -1;
		}

		HunyanQuestionNpcConfig &npc_cfg = m_question_npc_cfg_list[index];
		npc_cfg.index = index;

		if (!GetSubNodeValue(data_element, "pos_x", npc_cfg.pos.x) || npc_cfg.pos.x <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "pos_y", npc_cfg.pos.y) || npc_cfg.pos.y <= 0)
		{
			return -3;
		}

		data_element = data_element->NextSiblingElement();
		++m_question_npc_cfg_count;
	}

	// npc数量至少大于等于题目数 
	if (m_question_npc_cfg_count < m_other_cfg.question_num)
	{
		return -4;
	}

	return 0;
}

int QingyuanConfig::InitQuestionConfig(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -1000;
	}

	short question_id = 0;
	short answer_id = 0;

	while (data_element != nullptr)
	{
		if (!GetSubNodeValue(data_element, "question_id", question_id) || question_id <= 0 || m_question_map.find(question_id) != m_question_map.end())
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "answer_id", answer_id) || answer_id < 0 || answer_id >= 4)
		{
			return -2;
		}

		m_question_map[question_id] = answer_id;
		data_element = data_element->NextSiblingElement();
	}

	if (static_cast<int>(m_question_map.size()) <= m_other_cfg.question_num)
	{
		return -3;
	}

	return 0;
}

int QingyuanConfig::InitQuestionRankConfig(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -1000;
	}

	m_question_rank_cfg_count = 0;
	int rank = 0;

	while (data_element != nullptr)
	{
		if (m_question_rank_cfg_count >= QINGYUAN_HUNYAN_RANK_REWRAD_CFG_COUNT)
		{
			return -100;
		}

		if (!GetSubNodeValue(data_element, "rank", rank) || rank <= 0)
		{
			return -1;
		}

		HunyanQuestionRankConfig &rank_cfg = m_question_rank_cfg_list[m_question_rank_cfg_count];
		rank_cfg.rank = rank;

		TiXmlElement *item_list_element = data_element->FirstChildElement("reward_item_list");
		if (nullptr == item_list_element)
		{
			return -200;
		}

		TiXmlElement *item_element = item_list_element->FirstChildElement("reward_item");
		while (item_element != nullptr)
		{
			if (rank_cfg.item_count >= MAX_ATTACHMENT_ITEM_NUM)
			{
				return -300;
			}

			if (!rank_cfg.item_list[rank_cfg.item_count].ReadConfig(item_element))
			{
				return -2;
			}

			++rank_cfg.item_count;
			item_element = item_element->NextSiblingElement();
		}

		++m_question_rank_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int QingyuanConfig::InitWeddingYuYueTimeCfg(TiXmlElement *RootElement)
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

	int seq = 0;
	int last_seq = -1;
	unsigned int last_apply_time = 0;
	unsigned int last_end = 0;
	while (NULL != data_element)
	{
		if (!GetSubNodeValue(data_element, "seq", seq) || seq < 0 || seq >= WEDDING_YUYUE_TIME_MAX || seq != last_seq + 1)
		{
			return -1;
		}

		last_seq = seq;

		WeddingYuYueTimeCfg::ConfigItem &cfg_item = m_hunyan_yuyue_time_cfg.cfg_list[seq];
		cfg_item.seq = seq;

		int apply_time = -1;
		if (!GetSubNodeValue(data_element, "apply_time", apply_time) || apply_time < 0)
		{
			return -2;
		}
		cfg_item.apply_time = ((apply_time / 100) % 24) * 3600 + (apply_time % 100) * 60;
		if (cfg_item.apply_time < last_apply_time)
		{
			return -3;
		}
		last_apply_time = cfg_item.apply_time;

		int begin_time = -1;
		if (!GetSubNodeValue(data_element, "begin_time", begin_time) || begin_time < 0)
		{
			return -4;
		}
		cfg_item.begin_time = ((begin_time / 100) % 24) * 3600 + (begin_time % 100) * 60;
		if (cfg_item.begin_time <= cfg_item.apply_time || cfg_item.begin_time <= last_end)
		{
			return -5;
		}

		int end_time = -1;
		if (!GetSubNodeValue(data_element, "end_time", end_time) || end_time < 0)
		{
			return -6;
		}
		cfg_item.end_time = ((end_time / 100) % 24) * 3600 + (end_time % 100) * 60;
		if (cfg_item.end_time <= cfg_item.begin_time)
		{
			return -7;
		}
		last_end = cfg_item.end_time;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int QingyuanConfig::InitTimeLimitBuyCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	int stage_num = 0;
	int opengame_day = 0;

	while (NULL != data_element)
	{
		if (!GetSubNodeValue(data_element, "opengame_day", opengame_day) || opengame_day <= 0)
		{
			return -1;
		}

		for (int i = 0; i < QINGYUAN_OPENGAME_DAY_MAX_NUM; ++i)
		{
			if (0 == m_time_limit_gift_cfg_list[i].openserver_day || opengame_day == m_time_limit_gift_cfg_list[i].openserver_day)
			{
				stage_num = i;
				break;
			}
		}

		QingyuanTimeLimitGiftCfg &buy_cfg = m_time_limit_gift_cfg_list[stage_num];
		buy_cfg.openserver_day = opengame_day;

		int seq = 0;
		if (!GetSubNodeValue(data_element, "seq", seq) || seq != buy_cfg.gift_cfg_max_valid_seq + 1 || seq < 0 || seq > QINGYUAN_TIME_LIMIT_BUY_CFG_COUNT)
		{
			return -2;
		}

		buy_cfg.gift_cfg_list[seq].seq = seq;

		if (!GetSubNodeValue(data_element, "gold_price", buy_cfg.gift_cfg_list[seq].gift_gold_price) || buy_cfg.gift_cfg_list[seq].gift_gold_price <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "client_des", buy_cfg.gift_cfg_list[seq].client_des) || buy_cfg.gift_cfg_list[seq].client_des.empty())
		{
			return -4;
		}

		{
			TiXmlElement *item_list_element = data_element->FirstChildElement("male_reward_item_list");
			if (nullptr == item_list_element)
			{
				return -5;
			}

			TiXmlElement *item_element = item_list_element->FirstChildElement("male_reward_item");

			while (nullptr != item_element)
			{
				if (buy_cfg.gift_cfg_list[seq].male_item_count >= MAX_ATTACHMENT_ITEM_NUM)
				{
					return -100;
				}

				if (!buy_cfg.gift_cfg_list[seq].male_item_list[buy_cfg.gift_cfg_list[seq].male_item_count++].ReadConfig(item_element))
				{
					return -6;
				}

				item_element = item_element->NextSiblingElement();
			}
		}

		{
			TiXmlElement *item_list_element = data_element->FirstChildElement("famale_reward_item_list");
			if (nullptr == item_list_element)
			{
				return -5;
			}

			TiXmlElement *item_element = item_list_element->FirstChildElement("famale_reward_item");

			while (nullptr != item_element)
			{
				if (buy_cfg.gift_cfg_list[seq].female_item_count >= MAX_ATTACHMENT_ITEM_NUM)
				{
					return -100;
				}

				if (!buy_cfg.gift_cfg_list[seq].female_item_list[buy_cfg.gift_cfg_list[seq].female_item_count++].ReadConfig(item_element))
				{
					return -6;
				}

				item_element = item_element->NextSiblingElement();
			}
		}

		buy_cfg.gift_cfg_max_valid_seq = seq;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

const QingyuanMarryLevelConfig * QingyuanConfig::GetMarryLevelCfg(int level)
{
	if (level < 0 || level > QINGYUAN_MARRY_MAX_LEVEL) return NULL;

	QingyuanMarryLevelConfig &cfg = m_marry_level_cfg[level];
	if (cfg.level != level) return NULL;

	return &cfg;
}

const QingyuanEquipSuitConfig * QingyuanConfig::GetQingyuanEquipSuitCfg(int type, int slot)
{
	if (type < 0 || type >= QINGYUAN_EQUIPSUIT_MAX_COUNT) return NULL;
	
	if (slot < 0 || slot >= QINGYUAN_EQUIPSUIT_SLOT_MAX_COUNT) return NULL;

	QingyuanEquipSuitConfig &cfg = m_qingyuan_equip_suit_cfg[type][slot];
	if (cfg.slot != slot || cfg.type != type) return NULL;

	return &cfg;
}


const int QingyuanConfig::GetQuestionNpcPosSeq(int pos_seq_list[], int max_count)
{
	if (m_question_npc_cfg_count <= 0) return 0;

	HunyanQuestionNpcConfig tmp_cfg_list[QINGYUAN_HUNYAN_QUESTION_NPC_CFG_COUNT];
	ARRAYCPY(tmp_cfg_list, m_question_npc_cfg_list);
	int rand_idx = 0;

	for (int i = 0; i < m_question_npc_cfg_count && i < QINGYUAN_HUNYAN_QUESTION_NPC_CFG_COUNT; ++i)
	{
		rand_idx = RandomNum(m_question_npc_cfg_count);

		static HunyanQuestionNpcConfig  tmp_cfg;
		tmp_cfg = tmp_cfg_list[rand_idx];
		tmp_cfg_list[rand_idx] = tmp_cfg_list[i];
		tmp_cfg_list[i] = tmp_cfg;
	}

	int get_count = 0;
	for (; get_count < max_count && get_count < m_question_npc_cfg_count && get_count < QINGYUAN_HUNYAN_QUESTION_NPC_CFG_COUNT;)
	{
		pos_seq_list[get_count] = tmp_cfg_list[get_count].index;
		++get_count;
	}

	return get_count;
}

const int QingyuanConfig::GetQuestionIdList(short question_id_list[], int max_count)
{
	int question_num = static_cast<int>(m_question_map.size());
	if (max_count <= 0 || question_num <= 0) return 0;

	int max_step = question_num / max_count;
	int idx = RandomNum(question_num) + 1;
	// 随机一个开始点，每次随机步长，步长不超过步长最大值确保不重复
	int get_count = 0;
	for (; get_count < max_count;)
	{
		if (m_question_map.find(idx) == m_question_map.end())
		{
			return get_count;
		}

		question_id_list[get_count++] = idx;
		idx = (idx + RandomNum(max_step) + 1) % question_num + 1;
	}

	return get_count;
}

bool QingyuanConfig::IsRightQustionAnswer(int question_id, int answer_id)
{
	std::map<short, short>::const_iterator it = m_question_map.find(question_id);

	if (it == m_question_map.end())
	{
		return false;
	}

	if (it->second == answer_id)
	{
		return true;
	}

	return false;
}

const HunyanQuestionRankConfig * QingyuanConfig::GetHunyanRankCfg(int rank)
{
	for (int i = 0; i < m_question_rank_cfg_count && i < QINGYUAN_HUNYAN_RANK_REWRAD_CFG_COUNT; ++i)
	{
		if (rank <= m_question_rank_cfg_list[i].rank)
		{
			return &m_question_rank_cfg_list[i];
		}
	}

	return nullptr;
}

const WeddingYuYueTimeCfg::ConfigItem *QingyuanConfig::GetWeddingYuYueTimeBySeq(int seq)
{
	if (seq < 0 || seq >= WEDDING_YUYUE_TIME_MAX) return nullptr;

	return &m_hunyan_yuyue_time_cfg.cfg_list[seq];
}

const QingyuanMarryConfig::ConfigItem * QingyuanConfig::GetHunyanCfg(int hunyan_type)
{
	if (hunyan_type >= 0 && hunyan_type < m_marry_cfg.cfg_count && hunyan_type < YUYUE_HUNYAN_TYPE_MAX)
	{
		return &m_marry_cfg.cfg_list[hunyan_type];
	}

	return NULL;
}

const QingyuanTimeLimitGiftCfg::GiftCfg * QingyuanConfig::GetTimeLimitGiftCfg(int openserver_day, int seq)
{
	if (seq <= 0 || seq > QINGYUAN_TIME_LIMIT_BUY_CFG_COUNT)
	{
		return nullptr;
	}

	for (int day_index = 0; day_index < QINGYUAN_OPENGAME_DAY_MAX_NUM; ++day_index)
	{
		if (openserver_day <= m_time_limit_gift_cfg_list[day_index].openserver_day)
		{
			if (seq <= m_time_limit_gift_cfg_list[day_index].gift_cfg_max_valid_seq)
			{
				return &m_time_limit_gift_cfg_list[day_index].gift_cfg_list[seq];
			}

			break;
		}
	}

	return nullptr;
}