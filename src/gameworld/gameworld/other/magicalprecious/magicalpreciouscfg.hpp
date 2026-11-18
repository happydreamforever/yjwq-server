#ifndef __MAGICAL_PRECIOUS_CONFIG_HPP__
#define __MAGICAL_PRECIOUS_CONFIG_HPP__

#include "servercommon/maildef.hpp"
#include "servercommon/struct/itemlistparam.h"
#include "gamedef.h"
#include "servercommon/configbase.h"
#include "servercommon/magicalpreciousdef.hpp"
#include <vector>

class TiXmlElement;

static const int MAGICAL_PRECIOUS_MAX_CHAPTER = MAGICAL_PRECIOUS_CHAPTER_COUNT;
static const int MAGICAL_PRECIOUS_MAX_REWARD_INDEX = MAGICAL_PRECIOUS_CHAPTER_COUNT * MAGICAL_PRECIOUS_CHAPTER_FLAG_COUNT;

enum CHAPTER_CONDITION_TYPE
{
	CONDITION_TYPE_INVALID = 0,

	CONDITION_TYPE_TOTAL_GONGJI,					// 攻击属性达到X
	CONDITION_TYPE_TOTAL_FANGYU,					// 防御属性达到X
	CONDITION_TYPE_TOTAL_MAXHP,						// 生命属性达到X
	CONDITION_TYPE_TOTAL_SHANBI,					// 闪避属性达到X
	CONDITION_TYPE_TOTAL_MINGZHONG,					// 命中属性达到X
	CONDITION_TYPE_TOTAL_BAOJI,						// 暴击属性达到X
	CONDITION_TYPE_TOTAL_JIANREN,					// 坚韧属性达到X

	CONDITION_TYPE_MOUNT_GRADE = 11,				// 坐骑阶数达到X
	CONDITION_TYPE_WING_GRADE,						// 羽翼阶数达到X
	CONDITION_TYPE_HALO_GRADE,						// 光环阶数达到X
	CONDITION_TYPE_SHENGONG_GRADE,					// 神弓阶数达到X
	CONDITION_TYPE_SHENYI_GRADE,					// 神翼阶数达到X
	CONDITION_TYPE_FIGHT_MOUNT_GRADE,				// 战斗坐骑阶数达到X
	CONDITION_TYPE_MOUNT_STAR,						// 坐骑星级达到X
	CONDITION_TYPE_WING_STAR,						// 羽翼星级达到X
	CONDITION_TYPE_HALO_STAR,						// 光环星级达到X
	CONDITION_TYPE_SHENGONG_STAR,					// 神弓星级达到X
	CONDITION_TYPE_SHENYI_STAR,						// 神翼星级达到X
	CONDITION_TYPE_FIGHT_MOUNT_STAR,				// 战斗坐骑星级达到X
	CONDITION_TYPE_FOOTPRINT_GRADE,					// 足迹阶数达到x

	CONDITION_TYPE_ALL_CAPACITY = 31,				// 综合战力达到X
	CONDITION_TYPE_RUNESYSTER_CAPACITY,				// 符文系统战力达到X
	CONDITION_TYPE_SHENGE_CAPACITY,					// 神格战力达到X
	CONDITION_TYPE_SHENZHOU_WEAPON_CAPACITY,		// 神州六器战力达到X
	CONDITION_TYPE_CHINESE_ZODIAC_CAPACITY,			// 星座战力达到X
	CONDITION_TYPE_JINGLING_CAPACITY,				// 精灵战力达到X
	CONDITION_TYPE_JINGLING_CHENGZHANG,				// 精灵成长达到X
	CONDITION_TYPE_JINGLING_WUXING,					// 精灵悟性达到X

	CONDITION_TYPE_EQUIP_STRENGTHEN = 41,			// 装备强化总等级达到X
	CONDITION_TYPE_EQUIP_STAR,						// 装备星级总等级达到X
	CONDITION_TYPE_EQUIP_STONE,						// 装备宝石总等级达到X
	CONDITION_TYPE_ROLE_LEVEL,						// 角色等级达到X
	CONDITION_TYPE_XIANNV_ZIZHI_LEVEL,				// 仙女资质等级达到X
	CONDITION_TYPE_RUNETOWER_LEVEL,					// 符文塔层数达到X
	CONDITION_TYPE_PATA_FB_LEVEL,					// 爬塔副本层数达到X
	CONDITION_TYPE_TUITU_FB_NORMAL,					// 普通推图本达到x章x节
	CONDITION_TYPE_TUITU_FB_HARD,					// 精英推图本达到x章x节

	CONDITION_TYPE_GUILD_TASK = 61,					// 完成公会任务总个数X
	CONDITION_TYPE_DAILY_TASK,						// 完成日常任务总个数X
	CONDITION_TYPE_WABAO,							// 挖宝总次数X
	CONDITION_TYPE_OPEN_GUILD_BOX,					// 开启公会宝箱总次数X
	CONDITION_TYPE_HOTSPRING_JOIN,					// 参与跨服温泉总次数X
	CONDITION_TYPE_HOTSPRING_ANSWER_RIGHT,			// 跨服温泉答题正确总次数X
	CONDITION_TYPE_MILLIONAIRE_BOX,					// 大富豪采集宝箱总次数X
	CONDITION_TYPE_HUSONG,							// 运镖总次数X
	CONDITION_TYPE_ENTER_EXP_FB,					// 进入经验副本总次数X
	CONDITION_TYPE_PASS_PHASE_FB,					// 通关阶段副本总次数X
	CONDITION_TYPE_WANGLING_TASK,					// 完成王陵探险任务总次数X
	CONDITION_TYPE_TIANJIANGCAIBAO_TASK,			// 完成天降财宝任务总次数X
	CONDITION_TYPE_SHUIJING_TASK,					// 完成水晶幻境任务总次数X
	CONDITION_TYPE_SHUIJING_GATHER,					// 水晶幻境采集水晶总次数X
	CONDITION_TYPE_KILL_MIKU_BOSS,					// 击杀秘窟boss总次数X
	CONDITION_TYPE_KILL_WORLD_BOSS,					// 击杀世界boss总次数X
	CONDITION_TYPE_KILL_ACTIVE_BOSS,				// 击杀活跃boss总次数X
	CONDITION_TYPE_KILL_DABAO_BOSS,					// 击杀打宝boss总次数X
	CONDITION_TYPE_KILL_ROLE_IN_FIGHTING,			// 击杀决斗场中附近的人X
	CONDITION_TYPE_MINE_TIMES,						// 挖矿X次
	CONDITION_TYPE_FISH_NUM,						// 鱼塘养鱼X次
	CONDITION_TYPE_SAILING_NUM,						// 航海X次
	CONDITION_TYPE_ONLINE_TIME,						// 在线X小时
	CONDITION_TYPE_KILL_THREE_TYPE_BOSS,			// 击杀活跃BOSS、世界BOSS、精英BOSS总数达X
	CONDITION_TYPE_KILL_MONSTER_NUM,				// 击杀怪物X只
	CONDITION_TYPE_ACTIVE_DEGREE,					// 活跃度到达X

	ZHUANGBEI_CONDITION_TYPE = 100,					// 装备X阶的X颜色X部位装备
	STONE_CONDITION_TYPE = 101,						// 穿戴一颗X等级X属性的宝石
	DUANZAO_CONDITION_TYPE = 102,					// 锻造X阶的X部位套装

	CONDITION_TYPE_WEAR_EQUIPMENT = 103,			// 装备X件Y阶Z品质装备
	CONDITION_TYPE_COLLECT_CARD = 104,				// 收集X套Y品质卡牌
	CONDITION_TYPE_XIANYUAN_EQUIP_LEVEL = 105,		// 仙缘装备总等级达到X级
	CONDITION_TYPE_WEAR_MARRY_EQUIPMENT = 106,		// 穿戴X件Y阶Z品质结婚装备
	CONDITION_TYPE_COLLECT_JINGLING = 107,			// 仙宠装备栏中有X个仙宠
	CONDITION_TYPE_WEAR_LEFT_GOUYU_ORDER = 108,		// 穿戴X阶左勾玉
	CONDITION_TYPE_WEAR_RIGHT_GOUYU_ORDER = 109,	// 穿戴X阶右勾玉
	CONDITION_TYPE_PRECIOUS_BOSS_SCORE = 110,		// 历史获得X秘藏积分
	CONDITION_TYPE_ACTIVE_SHENGZHOU_WEAPON = 111,	// 激活X个炼器
	CONDITION_TYPE_XIANNV_GONGMING_LEVEL = 112,		// 伙伴--共鸣总等级达到X级
	CONDITION_TYPE_XIANNV_SHENGWU_LEVEL = 113,		// 伙伴--神器总等级达到X级
	CONDITION_TYPE_LIEMING_COUNT = 114,				// 镶嵌X个Y品质命魂
	CONDITION_TYPE_SHENGE_COUNT = 115,				// 镶嵌X个Y品质玄图
	CONDITION_TYPE_SHENGZHOU_WEAPON_HUNYIN = 116,	// 镶嵌X个Y品质签文
	CONDITION_TYPE_SHENSHOU_COUNT = 117,			// 激活X个魔神
	CONDITION_TYPE_CHINESE_ZODIAC_LEVEL = 118,		// 生肖总等级达到X级
	CONDITION_TYPE_ACTIVE_GREATE_SOLDIER = 119,		// 激活x个名将

	MAX_CONDITION_TYPE,
};

struct MagicalPreciousOtherCfg
{
	MagicalPreciousOtherCfg(): open_level(0)
	{}

	int open_level;
};

struct MagicalPreciousChapterCfg
{
	MagicalPreciousChapterCfg():chapter_id(0), reward_index(0), condition_type(0), shenwang_reward(0), mojing_reward(0), bind_gold_reward(0), param_a(0), param_b(0), param_c(0){}

	short chapter_id;
	short reward_index;
	short condition_type;
	int shenwang_reward;
	int mojing_reward;
	int bind_gold_reward;
	int param_a;
	int param_b;
	int param_c;
	ItemConfigData reward_item[MAX_ATTACHMENT_ITEM_NUM];
};

struct MagicalPreciousFinishChapterRewardCfg
{
	MagicalPreciousFinishChapterRewardCfg():chapter_id(0), valid_time(0), reward_item_count(0) {}

	short chapter_id;
	int valid_time;

	int reward_item_count;

	static const int MAX_REWARD_ITEM_NUM = 6;
	ItemConfigData reward_item[MAX_REWARD_ITEM_NUM];
};

class MagicalPreciousCfg : public ConfigBase
{
public:
	MagicalPreciousCfg();
	~MagicalPreciousCfg();

	bool Init(const std::string &configname, std::string *err);

	const int GetMaxChapter(){return m_max_chapter_count;}
	const int GetChapterMaxRewardIndex(int chapter);
	const MagicalPreciousOtherCfg & GetOtherCfg() { return m_other_cfg; }
	const MagicalPreciousChapterCfg * GetChapterTaskCfg(short chapter, short reward_index);
	const MagicalPreciousFinishChapterRewardCfg * GetFinishChapterRewardCfg(short chapter);
	std::vector<const MagicalPreciousChapterCfg *> GetChapterCfgByCondition(int condition_type);

private:

	int InitOtherCfg(TiXmlElement *RootElement);
	int InitChapterTaskCfg(TiXmlElement *RootElement);
	int InitFinishChapterRewardCfg(TiXmlElement *RootElement);

	MagicalPreciousOtherCfg m_other_cfg;

	int m_max_chapter_count;
	int m_chapter_task_count[MAGICAL_PRECIOUS_MAX_CHAPTER];
	MagicalPreciousChapterCfg m_chapter_cfg[MAGICAL_PRECIOUS_MAX_CHAPTER][MAGICAL_PRECIOUS_MAX_REWARD_INDEX];

	MagicalPreciousFinishChapterRewardCfg m_chapter_finish_cfg[MAGICAL_PRECIOUS_MAX_CHAPTER];
};

#endif // __MAGICAL_PRECIOUS_CONFIG_HPP__

