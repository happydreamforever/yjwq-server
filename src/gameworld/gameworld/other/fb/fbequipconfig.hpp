#ifndef _FBEQUIPCONFIG_HPP_
#define _FBEQUIPCONFIG_HPP_

#include "servercommon/configbase.h"
#include "servercommon/fbdef.hpp"
#include "servercommon/struct/itemlistparam.h"
#include "gamedef.h"
#include <map>

/*
	精英须臾幻境
*/

struct FBEquipJumpLayerCfg
{
	FBEquipJumpLayerCfg() : target_layer(0), limit_time(0), enter_pos(0, 0) {}

	bool CanJump() const { return target_layer > 0; } 

	int target_layer;											// 跳层 目标层
	int limit_time;												// 跳层 限时
	ItemConfigData gift_item;									// 跳层礼包
	Posi enter_pos;												// 目标层入口坐标
};

struct FBEquipLayerCfg
{
	FBEquipLayerCfg() : layer(0), scene_id(0), is_mystery(true), show_layer(0), pass_exp(0) {}

	int layer;													// 层
	int scene_id;												// 场景ID
	bool is_mystery;											// 是否是神秘层
	int show_layer;												// 显示层
	int pass_exp;												// 通关经验
	FBEquipJumpLayerCfg jump_layer_cfg;							// 跳层配置
};

struct FBEquipMysteryShopItem
{
	FBEquipMysteryShopItem() : mystery_layer(0), gold_price(0), buy_limit(0) {}

	int mystery_layer;											// 对应的神秘层
	ItemConfigData item_cfg_data;								// 商品对应的物品信息
	int gold_price;												// 价格 非绑元宝
	int buy_limit;												// 限购
};

struct FBEquipOtherCfg
{
	FBEquipOtherCfg() : personal_double_cost_gold(0), team_double_cost_gold(0), trial_personal_end_scene_id(0), trial_personal_begin_scene_id(0), trial_personal_enter_pos(0, 0), 
		trial_task_id(0), guild_add_gongji_percent(0), join_times(0) {}

	int personal_double_cost_gold;								// 单人双倍消耗元宝
	int team_double_cost_gold;									// 组队双倍消耗元宝
	int trial_personal_end_scene_id;							// 新手引导 单人装备本结束场景id
	int trial_personal_begin_scene_id;							// 新手引导 单人装备本开始场景id
	Posi trial_personal_enter_pos;								// 新手引导 单人装备本进入坐标
	int trial_task_id;											// 新手引导 任务id
	int guild_add_gongji_percent;								// 仙盟加攻击百分比
	int join_times;												// 参与次数
};

class TiXmlElement;

class FBEquipConfig : public ConfigBase
{
public:
	FBEquipConfig();
	~FBEquipConfig();

	bool Init(const std::string &configname, std::string *err);

	const FBEquipLayerCfg * GetPersonalLayerCfgByLayer(int layer) const;
	const FBEquipLayerCfg * GetPersonalLayerCfgBySceneID(int scene_id) const;
	const FBEquipJumpLayerCfg * GetPersonalJumpCfgByLayer(int layer) const;
	const FBEquipJumpLayerCfg * GetPersonalJumpCfgBySceneID(int scene_id) const;
	const FBEquipMysteryShopItem * GetPersonalMysteryShopCfg(int shop_item_seq) const;
	int GetPersonalSceneIDByLayer(int layer);
	int GetPersonalLayerBySceneID(int scene_id);

	int GetTrialPersonalEnterSceneID(Posi *posi);
	int GetTrialPersonalEndSceneID() { return m_other_cfg.trial_personal_end_scene_id; }
	int GetTrialTaskID() { return m_other_cfg.trial_task_id; }

	const FBEquipOtherCfg & GetOtherCfg() { return m_other_cfg; }

	const FBEquipLayerCfg * GetTeamLayerCfgByLayer(int layer) const;
	const FBEquipLayerCfg * GetTeamLayerCfgBySceneID(int scene_id) const;
	const FBEquipJumpLayerCfg * GetTeamJumpCfgByLayer(int layer) const;
	const FBEquipJumpLayerCfg * GetTeamJumpCfgBySceneID(int scene_id) const;
	const FBEquipMysteryShopItem * GetTeamMysteryShopCfg(int shop_item_seq) const;
	int GetTeamSceneIDByLayer(int layer);
	int GetTeamLayerBySceneID(int scene_id);
	const int GetTeamMaxLayer() { return m_team_max_layer; }

	int GetPersonalFbMaxShowLayer() { return m_personal_fb_max_show_layer; }

private:
	int InitPersonalLayerCfg(TiXmlElement *RootElement);
	int InitPersonalMysteryShopCfg(TiXmlElement *RootElement);

	int InitOtherCfg(TiXmlElement *RootElement);

	int InitTeamLayerCfg(TiXmlElement *RootElement);
	int InitTeamMysteryShopCfg(TiXmlElement *RootElement);

	// 单人 层与场景对应关系
	std::map<int, FBEquipLayerCfg> m_personal_scene_to_layer_map;
	FBEquipLayerCfg m_personal_layer_cfg[FB_EQUIP_MAX_LAYER_ID + 1];
	
	// 单人 神秘层商店
	FBEquipMysteryShopItem m_personal_mystery_shop_list[FB_EQUIP_MAX_GOODS_SEQ];

	// 其他配置
	FBEquipOtherCfg m_other_cfg;

	// 组队 层与场景对应关系
	std::map<int, FBEquipLayerCfg> m_team_scene_to_layer_map;
	int m_team_max_layer;
	FBEquipLayerCfg m_team_layer_cfg[FB_EQUIP_MAX_LAYER_ID + 1];

	// 组队 神秘层商店
	FBEquipMysteryShopItem m_team_mystery_shop_list[FB_EQUIP_MAX_GOODS_SEQ];

	int m_personal_fb_max_show_layer;
};

#endif
