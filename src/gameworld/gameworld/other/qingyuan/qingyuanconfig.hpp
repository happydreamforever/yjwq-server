#ifndef __QING_YUAN_CONFIG_HPP__
#define __QING_YUAN_CONFIG_HPP__

#include "servercommon/struct/itemlistparam.h"
#include "servercommon/qingyuandef.hpp"
#include <map>
#include <vector>
#include "servercommon/activitydef.hpp"
#include "servercommon/configbase.h"

const static int QINGYUAN_HUNYAN_QUESTION_NPC_CFG_COUNT = 100;	// 答题npc配置数
const static int QINGYUAN_HUNYAN_RANK_REWRAD_CFG_COUNT = 10;	// 婚宴答题排行配置数
const static int QINGYUAN_TIME_LIMIT_BUY_CFG_COUNT = 32;		// 情缘限时礼包最大数
const static int QINGYUAN_OPENGAME_DAY_MAX_NUM = 32;			// 情缘开服天数最大数

#define QINGYUAN_CFG() LOGIC_CONFIG->GetQingyuanCfg()

struct ItemGridData;

struct QingyuanOtherConfig
{
	QingyuanOtherConfig() : marry_limit_level(0), marry_limit_intimacy(0), scene_id(0), birth_pos_x(0), birth_pos_y(0), fb_free_times_limit(0), fb_buy_times_limit(0), 
		fb_buy_times_gold_cost(0), divorce_limit_days(0), remarry_limit_days(0), divorce_limit_second(0), divorce_coin_cost(0), divorce_qingyuan_dec(0), divorce_intimacy_dec(0), couple_halo_trigger(0), open_times(0),
		lovecontract_price(0), marry_songhua_consume_glod(0), marry_songhua_fetch_meili(0), equip_add_per(0), question_num(0)
	{

	}
	int marry_limit_level;
	int marry_limit_intimacy;
	int scene_id;
	int birth_pos_x;
	int birth_pos_y;
	int fb_free_times_limit;
	int fb_buy_times_limit;
	int fb_buy_times_gold_cost;
	int divorce_limit_days;
	int remarry_limit_days;
	int divorce_limit_second;
	int divorce_coin_cost;
	int divorce_qingyuan_dec;
	int divorce_intimacy_dec;
	int couple_halo_trigger;
	ItemConfigData hunjie_item;
	ItemConfigData bind_gold_hy_reward_item;
	ItemConfigData gold_hy_reward_item;
	int open_times;
	ItemConfigData lovecontract_title_boy;
	ItemConfigData lovecontract_title_girl;
	int lovecontract_price;

	ItemConfigData marry_zhufu_fetch_item;
	ItemConfigData marry_songhua_fetch_item;
	int marry_songhua_consume_glod;
	int marry_songhua_fetch_meili;

	int equip_add_per;

	int question_num = 0;
	int question_right_answer_score = 0;
	int question_right_answer_exp = 0;
	int question_right_answer_coin = 0;
	int question_wrong_answer_score = 0;
	int question_wrong_answer_exp = 0;
	int question_wrong_answer_coin = 0;

	int remind_times = 0;

	int other_halo_add_per = 0;					// 对方情缘光环增加比例
};

enum HUNYAN_ZHUFU_TYPE 
{
	HUNYAN_ZHUFU_TYPE_INVALID = 0,
	
	HUNYAN_ZHUFU_TYPE_9DUO_MEIGUI,							// 9朵玫瑰 
	HUNYAN_ZHUFU_TYPE_99DUO_MEIGUI,							// 99朵玫瑰 
	HUNYAN_ZHUFU_TYPE_999DUO_MEIGUI,						// 999朵玫瑰 
	HUNYAN_ZHUFU_TYPE_1_YUANBAO,							// 1个元宝
	HUNYAN_ZHUFU_TYPE_66_YUANBAO,							// 66个元宝
	HUNYAN_ZHUFU_TYPE_88_YUANBAO,							// 88个元宝

	HUNYAN_ZHUFU_TYPE_MAX,
};

struct HunyanZhufuItem
{
	HunyanZhufuItem() : gift_gold(0), price_gold(0)	{}

	ItemConfigData gift_item;
	int gift_gold;

	int price_gold;
};

struct HunyanGatherPos
{
	const static int GATHER_MAX_COUNT_HAOHUA = 20;

	HunyanGatherPos() : pos_count(0) 
	{
		memset(pos_list, 0, sizeof(pos_list));
	}

	int pos_count;
	Posi pos_list[GATHER_MAX_COUNT_HAOHUA];
};

struct QingyuanFBBossPos
{
	const static int MAX_ITEM_COUNT = 2;

	QingyuanFBBossPos() : pos_count(0) 
	{
		memset(pos_list, 0, sizeof(pos_list));
	}

	int pos_count;
	Posi pos_list[MAX_ITEM_COUNT];
};

struct HunyanConfig
{
	HunyanConfig()
		: hunyan_scene_id(0), hunyan_birth_pos_x(0), hunyan_birth_pos_y(0), standby_s(0), start_s(0),
		free_fahongbao_num(0), buy_hongbao_gold(0), buy_max_hongbao(0), hongbao_gather_id(0),
		give_hongbao_num(0), random_hongbao_dis(0),
		hongbao_feedback(0), free_yanhua_num(0), buy_yanhua_gold(0),
		gathar_id(0), diamonds_hy_gather_max(0), bind_diamonds_hy_gather_max(0), hongbao_reward_bind_gold(0),
		jiuxi_gather_time(0), paohuaqiu_gather_time(0), hongbao_gather_time(0), answer_question_rank_reward_times(0)
	{

	}

	int hunyan_scene_id;
	int hunyan_birth_pos_x;
	int hunyan_birth_pos_y;

	int standby_s;
	int start_s;

	int free_fahongbao_num;
	int buy_hongbao_gold;
	int buy_max_hongbao;
	int hongbao_gather_id;
	int give_hongbao_num;
	Posi hongbao_pos;
	int random_hongbao_dis;
	int hongbao_feedback;

	int free_yanhua_num;
	int buy_yanhua_gold;

	int gathar_id;
	int diamonds_hy_gather_max;
	int bind_diamonds_hy_gather_max;
	int hongbao_reward_bind_gold;

	int jiuxi_gather_time;
	int paohuaqiu_gather_time;				// 烟花采集时间	
	int hongbao_gather_time;				// 绣球采集时间
	int answer_question_rank_reward_times;	// 每天答题领奖次数

};

struct QingyuanMarryConfig
{
	const static int CONFIG_ITEM_MAX_COUNT = 8;

	struct ConfigItem
	{
		ConfigItem() : marry_type(0), need_gold(0), need_coin(0), reward_item_count(0)
		{

		}

		int marry_type;
		int need_gold;
		int need_coin;

		int reward_item_count;
		ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
	};

	QingyuanMarryConfig() : cfg_count(0)
	{

	}

	int cfg_count;
	ConfigItem cfg_list[CONFIG_ITEM_MAX_COUNT];
};

struct QingyuanFBMonsterWavesConfig
{
	const static int CONFIG_ITEM_MAX_COUNT = 30;

	struct ConfigItem
	{
		ConfigItem() : waves_num(0), monster_id(0), monster_num(0), boss_id(0), boss_num(0) {}

		int waves_num;

		int monster_id;
		int monster_num;
		int boss_id;
		int boss_num;
	};

	QingyuanFBMonsterWavesConfig() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[CONFIG_ITEM_MAX_COUNT];
};

struct QingyuanFBRewardConfig
{
	const static int CONFIG_ITEM_MAX_COUNT = 30;

	struct ConfigItem
	{
		ConfigItem() : seq(0), wave_num(0), stuff_id(0), stuff_num(0), exp_reward(0) {}

		int seq;

		int wave_num;
		int stuff_id;
		int stuff_num;
		int exp_reward;
	};

	QingyuanFBRewardConfig() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[CONFIG_ITEM_MAX_COUNT];
};

struct QingyuanFBMonsterPosConfig
{
	const static int CONFIG_ITEM_MAX_COUNT = 30;

	QingyuanFBMonsterPosConfig() : cfg_count(0) {}

	int cfg_count;
	Posi cfg_list[CONFIG_ITEM_MAX_COUNT];
};

struct QingyuanCardConfig
{
	struct ConfigItem
	{
		ConfigItem() : card_id(-1), card_level(-1), need_role_level(1), comsume_item_id_1(0), comsume_item_num_1(0), comsume_item_id_2(0), comsume_item_num_2(0),
			comsume_item_id_3(0), comsume_item_num_3(0), gongji(0), fangyu(0), maxhp(0) {}
	
		int card_id;
		int card_level;
		int need_role_level;

		int comsume_item_id_1;
		int comsume_item_num_1;
		int comsume_item_id_2;
		int comsume_item_num_2;
		int comsume_item_id_3;
		int comsume_item_num_3;

		int gongji;
		int fangyu;
		int maxhp;
	};

	QingyuanCardConfig() : card_id(-1), card_max_level(-1) {}

	const QingyuanCardConfig::ConfigItem * GetCardItemCfg(int card_level) const;

	int card_id;
	int card_max_level;
	ConfigItem card_level_cfglist[QINGYUAN_CARD_MAX_LEVEL + 1];
};

struct EquipUpLevelConfig
{
	struct EquipStarItemConfig
	{
		EquipStarItemConfig(): equip_id(0), star(0), max_exp(0), baoji_rate(0), gongji(0), fangyu(0), maxhp(0), mingzhong(0), shanbi(0) {}

		ItemID equip_id;
		short star;
		int max_exp;
		short baoji_rate;
		int gongji;
		int fangyu;
		int maxhp;
		int mingzhong;
		int shanbi;
	};

	EquipStarItemConfig star_cfg_list[QINGYUAN_EQUIP_MAX_STAR + 1];
};

struct EquipUpLevelStuffConfig
{
	EquipUpLevelStuffConfig(): stuff_id(0), add_exp(0), add_baoji_exp(0) {}

	ItemID stuff_id;
	int add_exp;
	int add_baoji_exp;
};


struct EquipUpLevelGoldConfig
{
	EquipUpLevelGoldConfig(): times_min(0), times_max(0), cost_gold(0) {}

	int times_min;
	int times_max;
	int cost_gold;
};

struct QingyuanCoupleHaloLevelConfig
{
	QingyuanCoupleHaloLevelConfig(): halo_type(0), level(0), pre_halo_type(0), pre_halo_level(0), stuff_id_man(0), stuff_id_woman(0), stuff_count(0),
		maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0)
	{}

	int halo_type;
	int level;

	int is_active_image;

	int pre_halo_type;
	int pre_halo_level;

	int stuff_id_man;
	int stuff_id_woman;
	int stuff_count;

	int maxhp;
	int gongji;
	int fangyu;
	int mingzhong;
	int shanbi;
	int baoji;
	int jianren;
};

struct QingyuanBlessRewardConfig
{
	QingyuanBlessRewardConfig() {}

	ItemConfigData reward_item;
};

struct QingyuanFBBuffConfig
{
	QingyuanFBBuffConfig() : buff_gongjing_per(0), cost_gold(0), continue_time_s(0), add_gold_per(0) { }

	int buff_gongjing_per;
	int cost_gold;
	int continue_time_s;
	int add_gold_per;
};

struct QingyuanHunyanActiviryConfig
{
	QingyuanHunyanActiviryConfig() : uplevel_stuff_id(0), paohuaqui_gather_id(0), paohuaqiu_num(0), paohuaqiu_cd_s(0), random_huaqiu_dis(0), phq_gather_max_count(0), phq_reward_diamonds(0), per_day_saxianhua_count(0), saxianhua_count(0),
		saxianhua_reward_diamonds(0), saxianhua_get_hunjie_stuff_per(0), saxainhua_get_stuff_num(0),
		zhufu_get_diamonds(0), zhufu_get_hunjie_stuff_per(0), zhufu_get_hunjie_stuff_count(0), be_zhufu_get_hunjie_stuff_count(0), food_gather_id(0), food_get_diamonds(0),
		food_get_diamonds_per(0), food_get_exp(0), food_get_hunjie_stuf_num(0), food_other_reward_item_per(0), join_yanhui_max_count(0),
		per_day_max_bind_diamonds(0), per_day_max_stuff_num(0), per_day_max_exp(0), per_day_max_rose_num(0), per_day_max_other_stuff_num(0), bind_diamonds_hy_can_phq(0), paohuaqiu_times(0), hunyan_gather_day_max_stuff_num(0), 
		be_zhufu_get_hunjie_stuff_limit(0), zhufu_get_hunjie_stuff_limit(0), per_day_max_gather_huaqiu_num(0), per_session_max_bless_times(0),
		guest_bless_free_times(0), guest_bless_need_gold(0)
	{

	}

	int uplevel_stuff_id;
	int paohuaqui_gather_id;
	int paohuaqiu_num;
	int paohuaqiu_cd_s;
	Posi paohuaqiu_pos;
	int random_huaqiu_dis;
	int phq_gather_max_count;
	int phq_reward_diamonds;
	ItemConfigData gather_hq_reward_item;
	ItemConfigData pao_hq_reward_item;

	int per_day_saxianhua_count;
	int saxianhua_count;
	int saxianhua_reward_diamonds;
	int saxianhua_get_hunjie_stuff_per;
	int saxainhua_get_stuff_num;

	int zhufu_get_diamonds;
	int zhufu_get_hunjie_stuff_per;
	int zhufu_get_hunjie_stuff_count;
	int be_zhufu_get_hunjie_stuff_count;

	int food_gather_id;
	int food_get_diamonds;
	int food_get_diamonds_per;
	int food_get_exp;
	int food_get_hunjie_stuf_num;
	int food_other_reward_item_per;
	ItemConfigData food_other_reward_item;

	int join_yanhui_max_count;

	int per_day_max_bind_diamonds;
	int per_day_max_stuff_num;
	int per_day_max_exp;
	int per_day_max_rose_num;
	int per_day_max_other_stuff_num;
	int bind_diamonds_hy_can_phq;

	int paohuaqiu_times;
	int hunyan_gather_day_max_stuff_num;
	int be_zhufu_get_hunjie_stuff_limit;
	int zhufu_get_hunjie_stuff_limit;

	int per_day_max_gather_huaqiu_num;
	int per_session_max_bless_times;

	int guest_bless_free_times;							// 宾客祝福免费次数
	int guest_bless_need_gold;							// 宾客祝福需要元宝

	ItemConfigData guest_bless_reward_item;	// 宾客祝福奖励物品
};

struct QingyuanHunliTypeConfig
{
	QingyuanHunliTypeConfig() : hunli_type(0), need_bind_gold(0), need_gold(0), title_id(0){}
	int hunli_type;
	int need_bind_gold;
	int need_gold;
	int title_id;
	ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
};

struct QingyuanMarryLevelConfig
{
	QingyuanMarryLevelConfig() : level(0), up_level_exp(0), maxhp(0), gongji(0), fangyu(0),
		mingzhong(0), shanbi(0), baoji(0), jianren(0)
	{

	}

	int level;
	int up_level_exp;

	int maxhp;											// 气血
	int gongji;											// 攻击
	int fangyu;											// 防御
	int mingzhong;										// 命中
	int shanbi;											// 闪避
	int baoji;											// 暴击
	int jianren;										// 坚韧
};

struct QingyuanEquipSuitConfig
{
	QingyuanEquipSuitConfig() : type(0), slot(0), man_item(0), woman_item(0), color_limit(0), order_limit(0), banglv_add_per(0),
		maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0)
	{

	}

	int type;
	int slot;

	int man_item;
	int woman_item;

	int color_limit;
	int order_limit;

	int banglv_add_per;

	int maxhp;											// 气血
	int gongji;											// 攻击
	int fangyu;											// 防御
	int mingzhong;										// 命中
	int shanbi;											// 闪避
	int baoji;											// 暴击
	int jianren;										// 坚韧
};

struct QingyuanLoveContractReward
{
	QingyuanLoveContractReward() : day(0), return_bind_gold(0)
	{
		
	}

	int day;
	ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
	int return_bind_gold;
};

struct HunyanQuestionNpcConfig
{
	HunyanQuestionNpcConfig() : index(0), pos(0, 0) {}

	int index;
	Posi pos;
};

struct HunyanQuestionRankConfig
{
	HunyanQuestionRankConfig() : rank(0), item_count(0) {}

	int rank;
	int item_count;
	ItemConfigData item_list[MAX_ATTACHMENT_ITEM_NUM];
};

struct WeddingYuYueTimeCfg
{
	struct ConfigItem
	{
		int seq = 0;
		unsigned int apply_time = 0;
		unsigned int begin_time = 0;
		unsigned int end_time = 0;
	};

	ConfigItem cfg_list[WEDDING_YUYUE_TIME_MAX];
};

struct QingyuanTimeLimitGiftCfg
{
	struct GiftCfg
	{
		GiftCfg() : seq(0), gift_gold_price(0), male_item_count(0), female_item_count(0) {}

		int seq;
		int gift_gold_price;
		std::string client_des;
		int male_item_count;
		ItemConfigData male_item_list[MAX_ATTACHMENT_ITEM_NUM];
		int female_item_count;
		ItemConfigData female_item_list[MAX_ATTACHMENT_ITEM_NUM];
	};

	QingyuanTimeLimitGiftCfg() : openserver_day(0), gift_cfg_max_valid_seq(0) {}

	int openserver_day;
	int gift_cfg_max_valid_seq;
	GiftCfg gift_cfg_list[QINGYUAN_TIME_LIMIT_BUY_CFG_COUNT + 1];
};

class QingyuanConfig : public ConfigBase
{
public:
	QingyuanConfig();
	~QingyuanConfig();

	bool Init(const std::string &configname, std::string *err);

	const HunyanConfig & GetHunyanConfig() { return m_hunyan_cfg; }

	const QingyuanMarryConfig::ConfigItem * GetMarryCfg(int marry_type);
	const QingyuanOtherConfig & GetOtherCfg() { return m_other_cfg; }
	const QingyuanFBMonsterWavesConfig & GetWaveCfg() { return m_fb_monster_wave_cfg; }
	const QingyuanFBMonsterPosConfig & GetPosCfg() { return m_fb_monster_pos_cfg; }
	const QingyuanCardConfig * GetCardCfg(int card_id);

	const QingyuanFBRewardConfig & GetFBRewardCfg() { return m_fb_reward_cfg; }
	const QingyuanFBBuffConfig & GetFBBuffCfg() { return m_fb_buff_cfg; }
	const QingyuanFBBossPos & GetFBBossPosCfg() { return m_fb_boss_pos_cfg; }

	int GetMaxWaveCount();
	int GetMonsterIDByWaveIndex(int index);

	const QingyuanBlessRewardConfig & GetBlessRewardCfg() { return m_bless_reward_cfg; }

	const HunyanGatherPos & GetHunyanGatherCfg() { return m_hunyan_gather_cfg; }
	const int GetQingyuanCardMaxID() { return m_qingyuan_card_max_id; }

	const EquipUpLevelConfig::EquipStarItemConfig *GetEquipStarCfg(ItemID item_id, short star);
	const EquipUpLevelConfig::EquipStarItemConfig *GetNextEquipStarCfg(ItemID item_id, short star);
	void GetEquipUpLevelStuffAddExp(ItemID item_id, int *exp, bool is_baoji);
	void GetEquipUpLevelCostGold(int times, int *cost_gold); 
	const int GetEquipMaxId() { return m_equip_max_id; }
	const bool SetHunJieInitLevel(ItemGridData *item_grid_data);

	const int GetQingyuanCoupleHaloMaxType() { return m_couple_halo_max_type_count; }
	const QingyuanCoupleHaloLevelConfig * GetQingyuanCoupleHaloLevelCfg(int halo_type, int level);

	const int getQingyuanBlessPriceGold() { return m_bless_price_gold; }
	const QingyuanHunyanActiviryConfig * GetQingyuanHunyanActivityCfg() { return &m_hunyan_activity_cfg; }

	const QingyuanHunliTypeConfig * GetQingyuanHunliTypeConfig(int hunli_type);

	const QingyuanMarryLevelConfig * GetMarryLevelCfg(int level);
	const QingyuanEquipSuitConfig * GetQingyuanEquipSuitCfg(int type, int slot);

	const QingyuanLoveContractReward * GetLoveContractReward(int day_num);
	const std::vector<Posi> & GetQingyuanPhqRandomVec();

	const std::vector<Posi> & GetQingyuanHongbaoRandomVec();

	const int GetQuestionNpcPosSeq(int pos_seq_list[], int max_count);
	const int GetQuestionIdList(short question_id_list[], int max_count);
	bool IsRightQustionAnswer(int question_id, int answer_id);
	const HunyanQuestionRankConfig * GetHunyanRankCfg(int rank);

	const WeddingYuYueTimeCfg &GetWeddingYuYueTime() { return m_hunyan_yuyue_time_cfg; }
	const WeddingYuYueTimeCfg::ConfigItem * GetWeddingYuYueTimeBySeq(int seq);

	const QingyuanMarryConfig::ConfigItem * GetHunyanCfg(int hunyan_type);

	int GetOtherHaloAddPer() { return m_other_cfg.other_halo_add_per; }
	int GetHunliTypeCount() { return m_hunli_type_cfg_list_count; }

	const QingyuanTimeLimitGiftCfg::GiftCfg * GetTimeLimitGiftCfg(int openserver_day, int seq);

private:
	int InitOtherConfig(TiXmlElement *RootElement);
	int InitMarryConfig(TiXmlElement *RootElement);
	int InitMonsterWaveConfig(TiXmlElement *RootElement);
	int InitMonsterPosConfig(TiXmlElement *RootElement);
	int InitHunyanConfig(TiXmlElement *RootElement);
	int InitHunyanGatherConfig(TiXmlElement *RootElement);
	int InitQingyuanCardConfig(TiXmlElement *RootElement);
	int InitEquipUpLevelConfig(TiXmlElement *RootElement);
	int InitEquipUpLevelStuffConfig(TiXmlElement *RootElement);
	int InitEquipUpLevelGoldConfig(TiXmlElement *RootElement);
	int InitBlessRewardConfig(TiXmlElement *RootElement);
	int initBlessPriceGoldConfig(TiXmlElement *RootElement);
	int initHunyanActiviryConfig(TiXmlElement *RootElement);

	int initFBRewardConfig(TiXmlElement *RootElement);
	int initFBBuffConfig(TiXmlElement *RootElement);
	int initFBBossPosConfig(TiXmlElement *RootElement);
	int initHunliTypeConfig(TiXmlElement *RootElement);
	int InitLoveContractReward(TiXmlElement *RootElement);
	int InitPhqRandomPos(TiXmlElement *RootElement);
	int InitHongbaoRandomPos(TiXmlElement *RootElement);

	int InitCoupleHaloLevelConfig(TiXmlElement *RootElement);

	int InitMarryLevelConfig(TiXmlElement *RootElement);
	int InitQingyuanEquipSuitConfig(TiXmlElement *RootElement);

	int InitQuestionNpcConfig(TiXmlElement  *RootElement);
	int InitQuestionConfig(TiXmlElement *RootElement);
	int InitQuestionRankConfig(TiXmlElement *RootElement);

	int InitWeddingYuYueTimeCfg(TiXmlElement *RootElement);
	int InitTimeLimitBuyCfg(TiXmlElement *RootElement);

	HunyanConfig m_hunyan_cfg;
	HunyanGatherPos m_hunyan_gather_cfg;

	QingyuanOtherConfig m_other_cfg;
	QingyuanMarryConfig m_marry_cfg;
	QingyuanFBMonsterWavesConfig m_fb_monster_wave_cfg;
	QingyuanFBMonsterPosConfig m_fb_monster_pos_cfg;
	QingyuanBlessRewardConfig m_bless_reward_cfg;
	QingyuanHunyanActiviryConfig m_hunyan_activity_cfg;

	QingyuanFBRewardConfig m_fb_reward_cfg;
	QingyuanFBBuffConfig m_fb_buff_cfg;
	QingyuanFBBossPos m_fb_boss_pos_cfg;

	int m_qingyuan_card_max_id;
	int m_bless_price_gold;
	QingyuanCardConfig m_qingyuan_card_cfglist[QINGYUAN_CARD_MAX_ID + 1];

	ItemID m_equip_max_id;
	std::map<ItemID, EquipUpLevelConfig> m_equip_uplevel_map;
	std::map<ItemID, EquipUpLevelStuffConfig> m_equip_uplevel_stuff_map;
	std::map<int, EquipUpLevelGoldConfig> m_equip_uplevel_gold_map;

	int m_couple_halo_max_type_count;
	QingyuanCoupleHaloLevelConfig m_couple_halo_level_cfg_list[QINGYUAN_COUPLE_HALO_MAX_TYPE][QINGYUAN_COUPLE_HALO_MAX_LEVEL + 1];

	int m_hunli_type_cfg_list_count;
	QingyuanHunliTypeConfig m_hunli_type_cfg_list[QINGYUAN_HUNLI_MAX_TYPE];

	QingyuanEquipSuitConfig m_qingyuan_equip_suit_cfg[QINGYUAN_EQUIPSUIT_MAX_COUNT][QINGYUAN_EQUIPSUIT_SLOT_MAX_COUNT];

	int m_marry_max_level;
	QingyuanMarryLevelConfig m_marry_level_cfg[QINGYUAN_MARRY_MAX_LEVEL + 1];

	std::vector<QingyuanLoveContractReward> m_love_contract_reward_vec;
	std::vector<Posi> m_phq_random_pos_vec;
	std::vector<Posi> m_hongbao_random_pos_vec;

	//-------------------------------------------------------------------------------------------
	int m_question_npc_cfg_count;
	HunyanQuestionNpcConfig m_question_npc_cfg_list[QINGYUAN_HUNYAN_QUESTION_NPC_CFG_COUNT];
	std::map<short, short> m_question_map;

	int m_question_rank_cfg_count;
	HunyanQuestionRankConfig m_question_rank_cfg_list[QINGYUAN_HUNYAN_RANK_REWRAD_CFG_COUNT];

	WeddingYuYueTimeCfg m_hunyan_yuyue_time_cfg;

	QingyuanTimeLimitGiftCfg m_time_limit_gift_cfg_list[QINGYUAN_OPENGAME_DAY_MAX_NUM];
};

#endif
