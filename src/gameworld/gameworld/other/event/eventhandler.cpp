#include "eventhandler.hpp"
#include "obj/character/role.h"
#include "obj/character/monster.h"
#include "internalcomm.h"
#include "scene/speciallogic/speciallogic.hpp"
#include "global/guild/guild.hpp"
#include "global/tuodan/tuodanmanager.hpp"
#include "global/guild/guildmanager.hpp"
#include "config/logicconfigmanager.hpp"
#include "config/sharedconfig/sharedconfig.h"
#include "global/bossfamily/bossfamilyconfig.hpp"
#include "other/rolegoal/rolegoalconfig.hpp"
#include "other/famousman/famousmanconfig.hpp"
#include "globalconfig/globalconfig.h"
#include "gamelog.h"
#include "scene/activityshadow/activityshadow.hpp"
#include "other/route/mailroute.hpp"
#include "servercommon/string/gameworldstr.h"
#include "global/worldstatus/worldstatus.hpp"
#include "global/challengefield/challengefield.hpp"
#include "obj/character/roleshadow.hpp"
#include "global/fishpool/fishpoolmanager.hpp"
#include "global/worldevent/worldeventmanager.hpp"
#include "global/bossfamily/bossfamilymanager.hpp"
#include "other/rolegoal/rolegoal.hpp"
#include "global/rank/topranker.hpp"
#include "global/randactivity/randactivitymanager.hpp"
#include "global/roleboss/rolebossmanager.h"
#include "global/combineserveractivity/combineserveractivitymanager.hpp"
#include "other/chengjiu/chengjiu.h"
#include "servercommon/chengjiudef.hpp"
#include "item/itempool.h"
#include "gameworld/other/fb/migongxianfumgr.hpp"
#include "scene/speciallogic/worldspecial/jinghuahusongmgr.hpp"
#include "scene/speciallogic/worldspecial/campdefendmanager.hpp"
#include "gameworld/gameworld/other/worldboss/worldbossshadow.hpp"
#include "global/globalrole/lovecontract/lovecontract.hpp"
#include "equipment/equipment.h"
#include "gameworld/npc/transmit/fbmanager.hpp"
#include "other/magicalprecious/magicalpreciouscfg.hpp"
#include "other/shenzhouweapon/shenzhouweapon.hpp"
#include "global/worldboss/worldbossbaseconfig.hpp"
#include "task/newtaskmanager.h"
#include "friend/friendmanager.h"
#include "other/vip/vip.hpp"
#include "other/shop/roleshop.hpp"
#include "other/daycounter/daycounter.hpp"
#include "other/activedegree/activedegree.hpp"
#include "other/welfare/welfare.hpp"
#include "other/mount/mountmanager.hpp"
#include "other/fightmount/fightmountmanager.hpp"
#include "other/roleactivity/roleactivity.hpp"
#include "other/wing/wingmanager.hpp"
#include "other/halo/halomanager.hpp"
#include "other/shengong/shengongmanager.hpp"
#include "other/shenyi/shenyimanager.hpp"
#include "other/footprint/footprint.hpp"
#include "other/cloak/cloakmanager.hpp"
#include "other/fb/rolemojiefb.hpp"
#include "other/discountbuy/discountbuy.hpp"
#include "other/zerogift/zerogift.hpp"
#include "other/monthcard/monthcard.h"
#include "other/shizhuang/shizhuang.h"
#include "other/cross/rolecross.h"
#include "other/xiannvshouhu/xiannvshouhumanager.hpp"
#include "other/jinglingguanghuan/jinglingguanghuanmanager.hpp"
#include "other/jinglingfazhen/jinglingfazhenmanager.hpp"
#include "other/goldvip/goldvip.hpp"
#include "other/famousman/famousman.hpp"
#include "other/magicalprecious/magicalprecious.hpp"
#include "global/globalrole/fighting/rolefighting.hpp"
#include "global/globalrole/globalrolemanager.hpp"
#include "equipment/equipmentmanager.h"
#include "other/jinglingadvantage/jinglingadvantage.hpp"
#include "other/molong/molong.h"
#include "other/shengxingzhuli/shengxingzhulimanager.hpp"
#include "other/runesystem/runesystem.hpp"
#include "other/roleotherfunc.hpp"
#include "other/fb/rolefbtowerdefend.hpp"
#include "gameworld/monster/monsterpool.h"
#include "other/rolecrossrandactivity/rolecrossrandactivity.hpp"
#include "other/circulationchongzhi/circulationchongzhi.hpp"
#include "other/talent/talent.hpp"
#include "scene/speciallogic/worldspecial/huangchenghuizhanmgr.hpp"
#include "obj/otherobj/fallingitem.h"
#include "global/rank/couplerankmanager.hpp"
#include "other/touzijihua/touzijihua.hpp"
#include "gameworld/chat/chatmanager.h"
#include "other/yaoshi/yaoshimanager.hpp"
#include "other/toushi/toushimanager.hpp"
#include "other/qilinbi/qilinbimanager.hpp"
#include "other/mask/maskmanager.hpp"
#include "other/xianbao/xianbaomanager.hpp"
#include "other/lingzhu/lingzhumanager.hpp"
#include "other/lingchong/lingchongmanager.hpp"
#include "other/linggong/linggongmanager.hpp"
#include "other/lingqi/lingqimanager.hpp"
#include "other/xiannv/xiannvmanager.hpp"
#include "other/redequipcollect/redequipcollect.hpp"
#include "other/jingling/jinglingconfig.hpp"
#include "other/greatesoldier/greatesoldier.hpp"
#include "other/jingling/jinglingmanager.h"
#include "other/jinjiesys/jinjiesysfunchelper.hpp"
#include "other/baby/baby.hpp"
#include "global/globalrole/litttlepet/littlepet.hpp"
#include "task/other/weekpaohuantask.hpp"

EventHandler::EventHandler()
{

}

EventHandler::~EventHandler()
{

}

EventHandler & EventHandler::Instance()
{
	static EventHandler event_handler;
	return event_handler;
}

void EventHandler::OnRoleHurtMonster(Role *role, Monster *monster, int &hurt)   // hurt < 0 是负数来的
{
	if (NULL == role || NULL == monster || 0 == hurt) 
	{
		return;
	}

	if (monster->IsWorldBossMonster())
	{
		role->GetRoleActivity()->OnAttackWorldBoss();
		WorldBossShadow::Instance().OnAttack(role, monster, hurt);
	}
	
	// 世界boss
	const BossFamilyMikuBossInfoCfg * miku_boss_info_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetMikuBossInfo(monster->GetMonsterId());
	if (NULL != miku_boss_info_cfg)
	{
		role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_WORLD_BOSS);
	}

	// 福利boss
	const WorldBossInfoCfg * world_boss_cfg = LOGIC_CONFIG->GetWorldBossConfig().GetWorldBossInfo(monster->GetMonsterId());
	if (NULL != world_boss_cfg)
	{
		role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_FULI_BOSS);
	}

	const int scene_id = monster->GetScene()->GetSceneID();

	if (Scene::IsBossFamilyScene(scene_id) || Scene::IsBossDongKuScene(scene_id) || Scene::IsDabaoBossScene(scene_id)
		|| Scene::IsActiveBossScene(scene_id) || Scene::IsXianjieBossScene(scene_id))
	{
		BossFamilyManager::Instance().OnAttack(role, monster, hurt);
	}

	// 周末boss
	if (ActivityShadow::Instance().GetWeekendBossBossID() == monster->GetMonsterId())
	{
		ActivityShadow::Instance().OnRoleHurtMonster(role, monster, hurt);
	}
}

void EventHandler::OnMonsterDisapper(Monster *monster)
{
	if (NULL == monster) 
	{
		return;
	}

	WorldEventManager::Instance().OnMonsterDisapper(monster);
}

void EventHandler::OnKillerRoleKillMonster(Role *role, Monster *monster)
{
	if (NULL == role || NULL == monster) 
	{
		return;
	}

	WorldEventManager::Instance().OnKillMonster(role, monster);
	ActivityShadow::Instance().OnKillMonster(role, monster);

	if (monster->IsBossMonster())
	{
		role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_KILLBOSS);
		role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_KILL_BOSS);
	}
	else
	{
		role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_KILL_MONSTER);
	}
}

void EventHandler::OnKillerTeamKillMonster(Role *role, Monster *monster)
{
	if (NULL == role || NULL == monster) 
	{
		return;
	}

	if (monster->IsBossMonster())
	{
		role->GetRoleActivity()->OnKillBoss(monster->GetMonsterId());
	}
}

void EventHandler::OnKillMonster(Role *role, int scene_id, const Posi &pos, int monster_id, int monster_level)
{
	if (NULL == role) return;
	
	role->GetTaskManager()->OnKillMonster(scene_id, pos, monster_id, monster_level);
	role->GetFBMojie()->OnKillMonster(monster_id);
	role->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_KILL_BOSS, 1, monster_id);
	role->GetRoleGoal()->CheckCond(COND_TYPE_KILL_BOSS, 1, monster_id);

	Guild *guild = GuildManager::Instance().GetGuild(role->GetUserId());
	if (NULL != guild)
	{
		guild->OnMemberKillMonter(role, monster_id);
	}
}

void EventHandler::OnKillCSABossCount(Role *killer, const MonsterInitParam *monster_param)
{
	//合服活动
	if (nullptr != killer && nullptr != monster_param)
	{
		killer->GetRoleActivity()->OnCombineServerKillBossActivity(monster_param->level);
	}
}

void EventHandler::OnStartGather(Role *role, int gather_id, ObjID obj_id, const Posi &gather_pos)
{
	if (NULL == role) return;

	role->GetShenzhouWeapon()->OnStartGather(gather_id);

	if (NULL != role->GetScene()) role->GetScene()->GetSpecialLogic()->OnStartGather(role, gather_id, obj_id, gather_pos);
}

void EventHandler::OnGather(Role *role, int gather_id, ObjID obj_id, const Posi &gather_pos)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnGather(gather_id);
	role->GetTaskManager()->OnBianshenTalk(Role::CHANGE_MODE_TASK_TYPE_GATHER, gather_id);
	role->GetShenzhouWeapon()->OnGather(gather_id);
	JingHuaHuSongMgr::Instance().OnGather(role, gather_id, obj_id, gather_pos);
	JinglingAdvantage::Instance().OnGather(role, gather_id, gather_pos);

	BossFamilyManager::Instance().OnPreciousBossGather(role, gather_id, gather_pos);
	BossFamilyManager::Instance().OnGather(role, obj_id, gather_id, gather_pos);

	role->GetRoleActivity()->OnRAPlantingTreeWatering(gather_id, obj_id);

	if (NULL != role->GetScene()) role->GetScene()->GetSpecialLogic()->OnGather(role, gather_id, obj_id, gather_pos);
}

void EventHandler::OnPickFallingItem(Role *role, FallingItem *falling_item, ItemDataWrapper *item_wrapper)
{
	if (NULL == role || NULL == falling_item)
	{
		return;
	}

	if (HuangchenghuizhanMgr::Instance().IsInHuangChengHuizhan(role))
	{
		HuangchenghuizhanMgr::Instance().CheckLogDropItem(role, falling_item->GetItemId());
	}

	if (NULL != role->GetScene() && NULL != role->GetScene()->GetSpecialLogic())
	{
		role->GetScene()->GetSpecialLogic()->OnPickFallingItem(role, falling_item, item_wrapper);
	}
}

void EventHandler::OnAddTitle(Role *role, int title_id)
{
	if (nullptr == role)
	{
		return;
	}

	role->GetJingLingMgr()->OnCheckSpecialJinglingReward(SpecialJinglingConfig::REWARD_TYPE_TITLE, title_id);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void EventHandler::OnCompleteTask(Role *role, TaskID task_id)
{
	if (NULL == role) return;

	role->GetMountManager()->OnCompleteTask(task_id);
	role->GetFightMountManager()->OnCompleteTask(task_id);
	role->GetWing()->OnCompleteTask(task_id);
	role->GetHalo()->OnCompleteTask(task_id);
	role->GetShengong()->OnCompleteTask(task_id);
	role->GetShenyi()->OnCompleteTask(task_id);
	role->GetFootPrint()->OnCompleteTask(task_id);
	role->GetCloakManager()->OnCompleteTask(task_id);
	role->GetXiannvShouhu()->OnCompleteTask(task_id);
	role->GetJinglingGuanghuan()->OnCompleteTask(task_id);
	role->GetJinglingFazhen()->OnCompleteTask(task_id);
	role->GetYaoShiManager()->OnCompleteTask(task_id);
	role->GetTouShiManager()->OnCompleteTask(task_id);
	role->GetQiLinBiManager()->OnCompleteTask(task_id);
	role->GetMaskManager()->OnCompleteTask(task_id);
	role->GetXianBaoManager()->OnCompleteTask(task_id);
	role->GetLingZhuManager()->OnCompleteTask(task_id);
	role->GetLingChongManager()->OnCompleteTask(task_id);
	role->GetLingGongManager()->OnCompleteTask(task_id);
	role->GetLingQiManager()->OnCompleteTask(task_id);
	role->GetGreateSoldier()->CheckOpenSystem();
}

void EventHandler::OnAddFriend(Role *role)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_OWN_FRIEND);
	
	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_ADD_FRIEND);
}

void EventHandler::OnChangeCapability(Role *role, int cap_type)
{
	if (NULL == role) return;
	
	role->OnChangeCapability(cap_type);
	role->GetRoleActivity()->OnChangeCapability(cap_type);
}

void EventHandler::OnRoleUpgradeLevel(Role *role, int old_level, int level)
{
	if (NULL == role) return;

	role->GetFriendManager()->OnRoleUpgradeLevel();
	role->GetRoleActivity()->OnRoleUpgradeLevel(old_level, level);
	role->GetRoleShop()->OnRoleLevelUp(old_level, level);
	role->GetTaskManager()->OnUpLevel(old_level, level);
	role->GetDiscountBuy()->OnRoleLevelChange(level);
//	role->GetWing()->OnRoleLevelChange();
	ChallengeField::Instance().OnUserLevelChange(role);
	FishPoolManager::Instance().OnUserLevelChange(role);

	role->GetMountManager()->OnRoleUpLevel(level);
	role->GetWing()->OnRoleUpLevel(level);
	role->GetHalo()->OnRoleUpLevel(level);
	role->GetShengong()->OnRoleUpLevel(level);
	role->GetShenyi()->OnRoleUpLevel(level);
	role->GetFootPrint()->OnRoleUpLevel(level);
	role->GetCloakManager()->OnRoleUpLevel(level);
	role->GetXiannvShouhu()->OnRoleUpLevel(level);
	role->GetJinglingGuanghuan()->OnRoleUpLevel(level);
	role->GetJinglingFazhen()->OnRoleUpLevel(level);
	role->GetFightMountManager()->OnRoleUpLevel(level);
	role->GetZeroGift()->OnRoleUpLevel(old_level, level);
	role->GetRuneSystem()->OnRoleUpLevel(old_level, level);
	role->GetShenzhouWeapon()->OnRoleUpLevel(level);
	role->GetYaoShiManager()->OnRoleUpLevel(level);
	role->GetTouShiManager()->OnRoleUpLevel(level);
	role->GetQiLinBiManager()->OnRoleUpLevel(level);
	role->GetMaskManager()->OnRoleUpLevel(level);
	role->GetXianBaoManager()->OnRoleUpLevel(level);
	role->GetLingZhuManager()->OnRoleUpLevel(level);
	role->GetLingChongManager()->OnRoleLevelChange(level);
	role->GetLingChongManager()->OnRoleUpLevel(level);
	role->GetLingGongManager()->OnRoleLevelChange(level);
	role->GetLingGongManager()->OnRoleUpLevel(level);
	role->GetLingQiManager()->OnRoleLevelChange(level);
	role->GetLingQiManager()->OnRoleUpLevel(level);
	role->GetGreateSoldier()->CheckOpenSystem();

	role->GetXiannvManager()->OnRoleUpLevel(old_level, level);		
	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_ROLE_LEVEL, level);
	role->GetRoleGoal()->CheckCond(COND_TYPE_ROLE_LEVEL, level, 0);
	role->GetFamousMan()->OnCheckFamousMan(FAMOUS_MAN_ROLE_LEVEL, level);
	role->GetBaby()->OnRoleUpLevel(old_level, level);
	role->GetWeekPaoHuanTask()->CheckAndAcceptTask(level);

	RoleFighting *fighting = GLOBAL_ROLE_MGR.GetRoleFighting(role->GetUID());
	if (NULL != fighting)
	{
		fighting->OnRoleUpLevel(role, level);
	}

	LittlePet * pet_info = GLOBAL_ROLE_MGR.GetLittlePet(role->GetUID());
	if (nullptr != pet_info)
	{
		pet_info->ActiveLittlePet(level);
	}
}

bool EventHandler::OnRMBBuy(Role* role, int chongzhi_num)
{
	if (role->GetTouzijihua()->OnBuyFoundation(chongzhi_num))
	{
		return true;
	}

	if (role->GetRoleActivity()->OnRARmbBugChestShopChongzhi(chongzhi_num))
	{
		return true;
	}

	if (role->GetRoleCrossRandActivity()->OnCloudPurchaseRMBBuyTicket(chongzhi_num))
	{
		return true;
	}	
	
	if (role->GetRoleActivity()->OnCSATouzijihuaBuy(chongzhi_num))
	{
		return true;
	}

	if (role->GetRoleActivity()->OnCSAFoundationBuy(chongzhi_num))
	{
		return true;
	}


	return false;
}

void EventHandler::OnAddChongzhi(Role *role, long long chongzhi_gold, bool is_notice_mail, int reason)
{
	if (NULL == role) return;

	{
		// 邮件通知 
		if (is_notice_mail)
		{
			static MailContentParam contentparam; contentparam.Reset();
			int length1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_money_chongzhi_subject);
			int length2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_money_chongzhi_content, static_cast<int>(chongzhi_gold));
			if (length1 > 0 && length2 > 0)
			{
				MailRoute::MailToUser(role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam, MAIL_TYPE_CHONGZHI);
			}
		}

	}

	if (SHAREDCONFIG->GetOpenServerConfig().IsIosExamine())
	{
		return;
	}

	//只有充值获得元宝才触发
	if (Money::GET_GOLD_REASON_CHONGZHI == reason)
	{
		role->GetWelfare()->OnAddChongZhi(chongzhi_gold);
		role->GetRoleActivity()->OnAddChongZhi(chongzhi_gold);
		CirculationChongzhi::Instance().OnAddchongzhi(role, static_cast<int>(chongzhi_gold));
	}

	role->GetVip()->AddVipExp(static_cast<int>(chongzhi_gold));
	role->GetGoldVip()->CheckAddScore(static_cast<int>(chongzhi_gold));	role->GetEquipmentManager()->NotifyStrengLevel(role);
	role->GetShengxingzhuliManager()->OnRoleChongzhi(static_cast<int>(chongzhi_gold));
	role->GetRoleCrossRandActivity()->OnAddChongZhi(chongzhi_gold);
}

void EventHandler::OnAddGoldBind(Role *role, long long gold_bind)
{
	if (NULL == role) return;
	if (gold_bind > 0)
	{
		role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_MONEY_GOLD_BIND, (unsigned int)gold_bind);
	}
}

void EventHandler::OnConsumeGold(Role *role, long long consume_gold)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnConsumeGold(consume_gold);
	role->GetMolong()->OnConsumeGold(static_cast<int>(consume_gold));
}

void EventHandler::OnShopBuyItem(Role *role, int buy_count, const ItemExtern::BuyItemInfo buy_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM], long long consume_gold, long long consume_bind_gold)
{
	if (NULL == role || buy_count <= 0) return;

	for (int i = 0; i < buy_count && i < ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM; ++ i)
	{
		long long buy_item_consume_gold = 0;
		long long buy_item_consume_bind_gold = 0;

		if (consume_bind_gold >= buy_list[i].consume_gold)
		{
			buy_item_consume_bind_gold = buy_list[i].consume_gold;
		}
		else
		{
			buy_item_consume_bind_gold = consume_bind_gold;
			buy_item_consume_gold = buy_list[i].consume_gold - buy_item_consume_bind_gold;
		}

		consume_bind_gold -= buy_item_consume_bind_gold;
		consume_gold -= buy_item_consume_gold;

		if (buy_item_consume_gold > 0) 
		{
			ROLE_LOG_QUICK10(LOG_TYPE_GET_ITEM, role, buy_list[i].item_id, LOG_GET_ITEM_WAY_SHOP, NULL, NULL, LOG_MONEY_TYPE_GOLD, buy_item_consume_gold, role->GetLevel(), role->GetRoleActivity()->GetHistoryChongZhi());
		}

		if (buy_item_consume_bind_gold > 0)
		{
			ROLE_LOG_QUICK10(LOG_TYPE_GET_ITEM, role, buy_list[i].item_id, LOG_GET_ITEM_WAY_SHOP, NULL, NULL, LOG_MONEY_TYPE_GOLD_BIND, buy_item_consume_bind_gold, role->GetLevel(), role->GetRoleActivity()->GetHistoryChongZhi());
		}

		gamelog::g_log_shop.printf(LL_INFO,"[Shop::Buy Succ][user[%d %s] item_id:%d num:%d consume_type:%d total_price:%d]", 
			role->GetUID(), role->GetName(), buy_list[i].item_id, buy_list[i].item_count, 2, buy_list[i].consume_gold); // 2主要是后台需要，以前预留，代表是元宝购买的意思，之前的项目有区分是用绑定或者非绑定元宝
	}
}

void EventHandler::OnGiveFlower(Role *role, int flower_num)
{
	if (NULL == role) return;
	{
		// 随机活动
		role->GetRoleActivity()->OnGiveFlower(flower_num);
	}
}

void EventHandler::OnBeGiveFlower(Role *role)
{
	if (NULL == role) return;
}

void EventHandler::OnVipLevelChange(Role *role)
{
	if (NULL == role) return;

	role->OnRoleBaseInfoChange();

	WorldStatus::Instance().OnUpgradeVipLevel(role->GetVip()->GetVipLevel());
	role->GetRoleActivity()->SendOpenGameActivityInfo();

	role->ReCalcAttr(CharIntAttrs::RECALC_REASON_VIPBUFF);
}

void EventHandler::OnMountUpgrade(Role *role, int old_grade, int to_grade)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnMountUpgrade(old_grade, to_grade);
	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_MOUNT_UPGRADE);

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_MOUNT_JIE, to_grade);
	role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_MOUNT_GRADE);

	if (to_grade > old_grade && to_grade > 0)
	{
		role->GetRoleActivity()->SendOpenGameActivityInfo();
		role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_MOUNT_GRADE);
		role->GetRoleGoal()->CheckCond(COND_TYPE_UPGRADE_MOUNT, 0, 0);
		role->GetFamousMan()->OnCheckFamousMan(FAMOUS_MAN_MOUNT_GRADE, to_grade);

		if (to_grade < MAX_UPGRADE_RECORD_COUNT)
		{
			WorldStatus::Instance().GetCommonData().total_upgrade_mount_record_list[to_grade]++;
		}
		
		JinjiesysFuncHelper::Instance().OnUpgrade(role, JINJIE_TYPE_MOUNT, old_grade, to_grade);
	}
}


void EventHandler::OnYaoShiUpgrade(Role *role, int old_grade, int to_grade)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnYaoShiUpgrade(old_grade, to_grade);

	//role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_MOUNT_UPGRADE);
	//role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_MOUNT_JIE, to_grade);

	if (to_grade > old_grade && to_grade > 0)
	{
		role->GetRoleActivity()->SendOpenGameActivityInfo();
		//role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_MOUNT_GRADE);
		//role->GetRoleGoal()->CheckCond(COND_TYPE_UPGRADE_MOUNT, 0, 0);
		//role->GetFamousMan()->OnCheckFamousMan(FAMOUS_MAN_MOUNT_GRADE, to_grade);

		if (to_grade < MAX_UPGRADE_RECORD_COUNT)
		{
			WorldStatus::Instance().GetCommonData().total_upgrade_yaoshi_record_list[to_grade]++;
		}
		
		JinjiesysFuncHelper::Instance().OnUpgrade(role, JINJIE_TYPE_YAOSHI, old_grade, to_grade);
	}
}

void EventHandler::OnTouShiUpgrade(Role *role, int old_grade, int to_grade)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnTouShiUpgrade(old_grade, to_grade);

	//role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_MOUNT_UPGRADE);
	//role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_MOUNT_JIE, to_grade);

	if (to_grade > old_grade && to_grade > 0)
	{
		role->GetRoleActivity()->SendOpenGameActivityInfo();
		//role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_MOUNT_GRADE);
		//role->GetRoleGoal()->CheckCond(COND_TYPE_UPGRADE_MOUNT, 0, 0);
		//role->GetFamousMan()->OnCheckFamousMan(FAMOUS_MAN_MOUNT_GRADE, to_grade);
		JinjiesysFuncHelper::Instance().OnUpgrade(role, JINJIE_TYPE_TOUSHI, old_grade, to_grade);

		if (to_grade < MAX_UPGRADE_RECORD_COUNT)
		{
			WorldStatus::Instance().GetCommonData().total_upgrade_toushi_record_list[to_grade]++;
		}
	}
}

void EventHandler::OnQiLinBiUpgrade(Role *role, int old_grade, int to_grade)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnQiLinBiUpgrade(old_grade, to_grade);

	//role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_MOUNT_UPGRADE);
	//role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_MOUNT_JIE, to_grade);

	if (to_grade > old_grade && to_grade > 0)
	{
		role->GetRoleActivity()->SendOpenGameActivityInfo();
		//role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_MOUNT_GRADE);
		//role->GetRoleGoal()->CheckCond(COND_TYPE_UPGRADE_MOUNT, 0, 0);
		//role->GetFamousMan()->OnCheckFamousMan(FAMOUS_MAN_MOUNT_GRADE, to_grade);
		JinjiesysFuncHelper::Instance().OnUpgrade(role, JINJIE_TYPE_QILINBI, old_grade, to_grade);

		if (to_grade < MAX_UPGRADE_RECORD_COUNT)
		{
			WorldStatus::Instance().GetCommonData().total_upgrade_qilinbi_record_list[to_grade]++;
		}
	}
}

void EventHandler::OnMaskUpgrade(Role *role, int old_grade, int to_grade)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnMaskUpgrade(old_grade, to_grade);

	//role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_MOUNT_UPGRADE);
	//role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_MOUNT_JIE, to_grade);

	if (to_grade > old_grade && to_grade > 0)
	{
		role->GetRoleActivity()->SendOpenGameActivityInfo();
		//role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_MOUNT_GRADE);
		//role->GetRoleGoal()->CheckCond(COND_TYPE_UPGRADE_MOUNT, 0, 0);
		//role->GetFamousMan()->OnCheckFamousMan(FAMOUS_MAN_MOUNT_GRADE, to_grade);
		JinjiesysFuncHelper::Instance().OnUpgrade(role, JINJIE_TYPE_MASK, old_grade, to_grade);

		if (to_grade < MAX_UPGRADE_RECORD_COUNT)
		{
			WorldStatus::Instance().GetCommonData().total_upgrade_mask_record_list[to_grade]++;
		}
	}
}

void EventHandler::OnXianBaoUpgrade(Role *role, int old_grade, int to_grade)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnXianBaoUpgrade(old_grade, to_grade);

	//role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_MOUNT_UPGRADE);
	//role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_MOUNT_JIE, to_grade);

	if (to_grade > old_grade && to_grade > 0)
	{
		role->GetRoleActivity()->SendOpenGameActivityInfo();
		//role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_MOUNT_GRADE);
		//role->GetRoleGoal()->CheckCond(COND_TYPE_UPGRADE_MOUNT, 0, 0);
		//role->GetFamousMan()->OnCheckFamousMan(FAMOUS_MAN_MOUNT_GRADE, to_grade);
		JinjiesysFuncHelper::Instance().OnUpgrade(role, JINJIE_TYPE_XIANBAO, old_grade, to_grade);

		if (to_grade < MAX_UPGRADE_RECORD_COUNT)
		{
			WorldStatus::Instance().GetCommonData().total_upgrade_xianbao_record_list[to_grade]++;
		}
	}
}

void EventHandler::OnLingZhuUpgrade(Role *role, int old_grade, int to_grade)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnLingZhuUpgrade(old_grade, to_grade);

	//role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_MOUNT_UPGRADE);
	//role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_MOUNT_JIE, to_grade);

	if (to_grade > old_grade && to_grade > 0)
	{
		role->GetRoleActivity()->SendOpenGameActivityInfo();
		//role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_MOUNT_GRADE);
		//role->GetRoleGoal()->CheckCond(COND_TYPE_UPGRADE_MOUNT, 0, 0);
		//role->GetFamousMan()->OnCheckFamousMan(FAMOUS_MAN_MOUNT_GRADE, to_grade);
		JinjiesysFuncHelper::Instance().OnUpgrade(role, JINJIE_TYPE_LINGZHU, old_grade, to_grade);
		if (to_grade < MAX_UPGRADE_RECORD_COUNT)
		{
			WorldStatus::Instance().GetCommonData().total_upgrade_lingzhu_record_list[to_grade]++;
		}
	}
}

void EventHandler::OnLingChongUpgrade(Role *role, int old_grade, int to_grade)
{
	if (nullptr == role) return;

	role->GetRoleActivity()->OnLingChongUpgrade(old_grade, to_grade);
	JinjiesysFuncHelper::Instance().OnUpgrade(role, JINJIE_TYPE_LINGCHONG, old_grade, to_grade);
}

void EventHandler::OnLingGongUpgrade(Role *role, int old_grade, int to_grade)
{
	if (nullptr == role) return;

	role->GetRoleActivity()->OnLingGongUpgrade(old_grade, to_grade);
	JinjiesysFuncHelper::Instance().OnUpgrade(role, JINJIE_TYPE_LINGGONG, old_grade, to_grade);
}

void EventHandler::OnLingQiUpgrade(Role *role, int old_grade, int to_grade)
{
	if (nullptr == role) return;

	role->GetRoleActivity()->OnLingQiUpgrade(old_grade, to_grade);
	JinjiesysFuncHelper::Instance().OnUpgrade(role, JINJIE_TYPE_LINGQI, old_grade, to_grade);
}

void EventHandler::OnFightMountUpgrade(Role *role, int old_grade, int to_grade)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnFightMountUpgrade(old_grade, to_grade);
	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_MO_QI_LEVEL, to_grade);
	role->GetRoleGoal()->CheckCond(COND_TYPE_UPGRADE_FIGHT_MOUNT, 0, 0);
	role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_FIGHT_MOUNT_GRADE);
	role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_FIGHT_MOUNT_GRADE);
	JinjiesysFuncHelper::Instance().OnUpgrade(role, JINJIE_TYPE_FIGHT_MOUNT, old_grade, to_grade);
}

void EventHandler::OnQibingUpgrade(Role *role, int old_grade, int to_grade)
{
	if (NULL == role) return;
}

void EventHandler::OnMountUpStar(Role *role, int old_star, int to_star)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_MOUNT_UP_STAR);

	if (to_star > old_star)
	{
		role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_MOUNT_STAR);
	}
}

void EventHandler::OnWingUpStar(Role *role, int old_star, int to_star)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_WING_UP_STAR);

	if (to_star > old_star)
	{
		role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_WING_STAR);
	}
}

void EventHandler::OnHaloUpStar(Role *role, int old_star, int to_star)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_HALO_UP_STAR);

	if (to_star > old_star)
	{
		role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_HALO_STAR);
	}
}

void EventHandler::OnShengongUpStar(Role *role, int old_star, int to_star)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_SHENGONG_UP_STAR);

	if (to_star > old_star)
	{
		role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_SHENGONG_STAR);
	}
}

void EventHandler::OnShenyiUpStar(Role *role, int old_star, int to_star)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_SHENYI_UP_STAR);

	if(to_star > old_star)
	{
		role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_SHENYI_STAR);
	}
}

void EventHandler::OnFightMountUpStar(Role *role, int old_star, int to_star)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_FIGHT_MOUNT_UP_STAR);

	if(to_star > old_star)
	{
		role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_FIGHT_MOUNT_STAR);
	}
}

void EventHandler::OnFootprintUpStar(Role *role, int old_star, int to_star)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_FOOTPRINT_UP_STAR);

	if (to_star > old_star)
	{
		role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_FOOTPRINT_STAR);
	}
}

void EventHandler::OnPutonEquip(Role *role, short equip_type, short color, short quality, short level, short xian_pin_count)
{
	if (NULL == role) return;

	role->GetShizhuang()->CheckActiveByCondition(SHIZHUANG_CHECK_ACTIVE_TYPE_EQUIP);
	role->GetRoleActivity()->OnPutonEquip();

	if (ItemBase::I_COLOR_ORANGE == color || ItemBase::I_COLOR_RED == color)
	{
		role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_EQU_1_STAR_AND_COLOR, xian_pin_count);
		role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_EQU_2_STAR_AND_COLOR, xian_pin_count);
	}
	if (ItemBase::I_COLOR_RED == color)
	{
		role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_EQU_3_STAR_AND_COLOR, xian_pin_count);
		role->GetFamousMan()->OnCheckFamousMan(FAMOUS_MAN_EQUIP_GRADE, color);
	}
	if (Equipment::E_TYPE_JIEZHI == equip_type)
	{
		role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_EQU_JIEZHI);
	}

	if (Equipment::E_TYPE_GOUYU_LEFT == equip_type)
	{
		role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_WEAR_LEFT_GOUYU_ORDER);
	}

	if (Equipment::E_TYPE_GOUYU_RIGHT == equip_type)
	{
		role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_WEAR_RIGHT_GOUYU_ORDER);
	}
	
	role->GetFBMojie()->OnPutonEquip(equip_type, quality, color);

	role->GetRoleGoal()->CheckCond(PERSONAL_GOAL_COND_INVALID_TYPE, 0, 0);
	role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_WEAR_EQUIPMENT);
	role->GetRedEquipCollect()->OnPutonEquip();
}

void EventHandler::OnTakeOffEquip(Role *role)
{
	if (NULL == role) return;

	role->GetShizhuang()->CheckActiveByCondition(SHIZHUANG_CHECK_ACTIVE_TYPE_EQUIP);
	role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_WEAR_EQUIPMENT);
}

void EventHandler::OnStrengthenConsumeCoin(Role *role, int consume_coin)
{
	if (NULL == role) return;

}

void EventHandler::OnKillWorldBoss(Role *role)
{
	if (NULL == role) return;

	role->OnKillWorldBoss();
	role->GetRoleActivity()->OnKillWorldBoss(role);

	{
		Guild *guild = GuildManager::Instance().GetGuild(role->GetUserId());
		if (NULL != guild)
		{
			guild->OnMemberKillWorldBoss();
		}
	}
}

void EventHandler::OnChangeCamp(Role *role, int camp)
{
}

void EventHandler::OnItemCompose(Role *role, int product_id, int num)
{
	if (NULL == role) return;

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_COMPOSE);
}

void EventHandler::OnPetOpenEgg(Role *role)
{
}

void EventHandler::OnEquipShenzhu(Role *role)
{
	if (NULL == role) return;
}

void EventHandler::OnReCalcAttr(Role *role, bool is_init)
{
	if (NULL == role) return;

	role->GetFBMojie()->OnChangeFangyu();
	
	if (!is_init)
	{
		role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_ALL_CAPACITY);
	}
}

void EventHandler::OnStrengthenEquipOperate(Role *role, int equip_index, int old_level, int to_level)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnStrengthenEquip(equip_index, old_level, to_level);

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_STRENGTH);

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_EQUIP_STRENGTH);
	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_PUTON_EQUIP_STRENGTH, to_level);

	role->GetRoleGoal()->CheckCond(COND_TYPE_TOTAL_STRENGTHEN, 0, 0);
	role->GetRoleGoal()->CheckCond(COND_TYPE_STRENGTHEN, 0, 0);
}


void EventHandler::OnUpStarEquipOperate(Role *role, int equip_index, int old_level, int to_level)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_UPSTAR);

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_EQUIP_UPSTAR);
	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_PUTON_EQUIP_STAR, to_level);

	role->GetRoleGoal()->CheckCond(COND_TYPE_TOTAL_UPSTAR, 0, 0);
	role->GetRoleGoal()->CheckCond(COND_TYPE_UPSTAR, 0, 0);
}

void EventHandler::OnInheritEquipOperate(Role *role, int equip_index1, int equip_index2)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_INHERIT);
}

void EventHandler::OnFuLingEquipOperate(Role *role, int equip_index1)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_FULIN);
}

void EventHandler::OnQunXianLuanDouKill(Role *role)
{
	if (NULL == role) return;
	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_YSZC_KILL_ROLE);
}

void EventHandler::OnQunXianLuanDouAssist(Role *role)
{
	if (NULL == role) return;
}

void EventHandler::OnChangeProf(Role *role, int prof)
{
}

void EventHandler::OnZhuanzhi(Role *role)
{

}

void EventHandler::OnAcceptHusongTask(Role *role)
{
	if (NULL == role) return;

	role->GetRoleCross()->OnCrossTeamFBOption(CROSS_TEAM_FB_STATE_OPTION_QUIT, 0, 0, 0);
	role->GetRoleActivity()->OnAcceptHusongTask();
	role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_HUSONG);

	gamelog::g_log_function_stats.printf(LL_INFO, "[Join][user[%s %d] type:HuSongTask times:1]", role->GetName(), UidToInt(role->GetUserId()));

	ROLE_LOG_QUICK10(LOG_TYPE_FUNCTION_STATUS, role, LOG_TYPE_FUNCTION_STATUS_TYPE_ACCEPT_HUSONG, 1, NULL, NULL, 
		role->GetLevel(), role->GetRoleActivity()->GetHistoryChongZhi(), 0, 0);
}

void EventHandler::OnAcceptDailyTask(Role *role)
{
	if (NULL == role) return;

	gamelog::g_log_function_stats.printf(LL_INFO, "[Join][user[%s %d] type:DailyTask times:1]", role->GetName(), UidToInt(role->GetUserId()));

	ROLE_LOG_QUICK10(LOG_TYPE_FUNCTION_STATUS, role, LOG_TYPE_FUNCTION_STATUS_TYPE_ACCEPT_DAILY, 1, NULL, NULL, 
		role->GetLevel(), role->GetRoleActivity()->GetHistoryChongZhi(), 0, 0);
}

void EventHandler::OnAcceptGuildTask(Role *role)
{
	if (NULL == role) return;

	gamelog::g_log_function_stats.printf(LL_INFO, "[Join][user[%s %d] type:GuildTask times:1]", role->GetName(), UidToInt(role->GetUserId()));

	ROLE_LOG_QUICK10(LOG_TYPE_FUNCTION_STATUS, role, LOG_TYPE_FUNCTION_STATUS_TYPE_ACCEPT_GUILDTASK, 1, NULL, NULL, 
		role->GetLevel(), role->GetRoleActivity()->GetHistoryChongZhi(), 0, 0);
}

void EventHandler::OnAcceptPaohuanTask(Role *role)
{
	if (NULL == role) return;
}

void EventHandler::OnEnterFBStory(Role *role)
{
	if (NULL == role) return;

}

void EventHandler::OnEnterFBExp(Role *role, int times)
{
	if (NULL == role) return;
	role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_EXP_FB);
	role->GetRoleGoal()->CheckCond(COND_TYPE_EXP_FB, 0, 0);
	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_EXP_FB_PASS_LEVEL, times);
	role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_EXP_FB_WAVE);
	role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_FB_EXP);
	role->GetMagicalPreciousManager()->AddConditionTimes(CONDITION_TYPE_ENTER_EXP_FB, 1);
}

void EventHandler::OnEnterFBCoin(Role *role)
{
	if (NULL == role) return;
}

void EventHandler::OnEnterFBEquip(Role *role, bool is_first, bool is_trial)
{
	if (NULL == role) return;
}

void EventHandler::OnEnterFBTowerDefendPerson(Role *role, bool is_first)
{
	if (NULL == role) return;

}

void EventHandler::OnEnterFBTowerDefendTeam(Role *role)
{
	if (NULL == role) return;
}

void EventHandler::OnEnterYaoShouGuangChang(Role *role)
{
	if (NULL == role) return;
}

void EventHandler::OnEnterSuoYaoTa(Role *role)
{
	if (NULL == role) return;
}

void EventHandler::OnEnterGuildFb(Role *role)
{
	if (NULL == role) return;
}

void EventHandler::OnEnterQingYuanFb(Role *role)
{
	if (NULL == role) return;
}

void EventHandler::OnPassYsjtTeamFb(Role *role)
{
	if (NULL == role) return;
}

void EventHandler::OnPassTowerDfendTeamFb(Role *role)
{
	if (NULL == role) return;
}

void EventHandler::OnPassMgxfTeamFb(Role *role)
{
	if (NULL == role) return;
}

void EventHandler::OnShuiJingGather(Role *role)
{
	if (NULL == role) return;

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_SJHJ_SHUI_JIN_COUNT);
	role->GetMagicalPreciousManager()->AddConditionTimes(CONDITION_TYPE_SHUIJING_GATHER, 1);
}

void EventHandler::OnAutoFbStory(Role *role)
{
	if (NULL == role) return;
}

void EventHandler::OnEnterQuanXianLuanDou(Role *role)
{
	if (NULL == role) return;

	role->GetWelfare()->OnJoinActivity(ACTIVITY_FIND_TYPE_QUNXIANLUANDOU);
	role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_YSZC);
}

void EventHandler::OnEnterGongchengzhan(Role *role)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnEnterGongchengzhan();
	role->GetWelfare()->OnJoinActivity(ACTIVITY_FIND_TYPE_GONGCHENGZHAN);
	role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_GCZ);
}

void EventHandler::OnEnterQuestion_2(Role *role)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnEnterQuestion_2();
	role->GetWelfare()->OnJoinActivity(ACTIVITY_FIND_TYPE_QUESTION_2);
	//role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_ANSWER);
}

void EventHandler::OnEnterHotSpring(Role *role)
{
	if (NULL == role) return;
	
	//role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_HOTSPRING);
}

void EventHandler::OnEnterTerritoryWar(Role *role)
{
	if (NULL == role) return;

	role->GetWelfare()->OnJoinActivity(ACTIVITY_FIND_TYPE_TERRITORYWAR);
	role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_LINGTUZHAN);
}

void EventHandler::OnEnterGuildBattle(Role *role)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnEnterGuildBattle();
	role->GetWelfare()->OnJoinActivity(ACTIVITY_FIND_TYPE_GUILDBATTLE);
	role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_GUILDBATTLE);
}

void EventHandler::OnEnterXianmengzhan(Role *role)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnEnterXianmengzhan();
}

void EventHandler::OnEnterZhuXieZhanChang(Role *role)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnEnterZhuXieZhanChang();
}

void EventHandler::OnEnterTianJiangCaiBao(Role *role)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnEnterTianJiangCaiBao();
	role->GetWelfare()->OnJoinActivity(ACTIVITY_FIND_TYPE_TIANJIANGCAIBAO);
	role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_TJCB);
}

void EventHandler::OnEnterWangLingExplore(Role *role)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnEnterWangLingExplore();
	role->GetWelfare()->OnJoinActivity(ACTIVITY_FIND_TYPE_WANGLINGEXPLORE);
	role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_WLTX);
}

void EventHandler::OnBuyFbCount(Role *role, int scene_type)
{
	if (NULL == role) return;

}


void EventHandler::OnChestShopXunBao(Role *role, int shop_type, int count, bool is_free)
{
	if (NULL == role) return;

	if (!is_free)
	{
		WorldStatus::Instance().OnXunbao(count);
		role->GetRoleActivity()->SendOpenGameActivityInfo();
	}

	// 随机活动
	role->GetRoleActivity()->OnChestShopXunBao(count, is_free);

	if (CHEST_SHOP_TYPE_JINGLING == shop_type)
	{
		for (int i = 0; i < count; i++)
		{
			role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_JINGLINT_CHOUHUN);
		}
	}
}

void EventHandler::OnRobHusong(Role *role)
{
}

void EventHandler::OnGuildGongXian(Role *role, int today_gongxian)
{
}

void EventHandler::OnCompleteHusongTask(Role *role, int task_color)
{
	if (NULL == role) return;
	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_HUSONG_TIMES);
	role->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_HUSONG_TASK, 1, 0);
	role->GetRoleGoal()->CheckCond(COND_TYPE_HUSONG_TASK, 1, 0);
	role->GetMagicalPreciousManager()->AddConditionTimes(CONDITION_TYPE_HUSONG, 1);
}

void EventHandler::OnEnterScene(Role *role, int scene_id)
{
	if (nullptr == role) return;

	if (Scene::IsWorldBossScene(scene_id))
	{
		WorldBossManager::Instance().OnEnterWorldBossScene(role);
	}
	else if (Scene::IsActiveBossScene(scene_id))
	{
		BossFamilyManager::Instance().OnEnterActiveBossScene(role, scene_id);
	}
}

void EventHandler::OnGuildDonate(Role *role, int donate_type, int donate_value)
{
	if (NULL == role)
	{
		return;
	}

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_GUILD_DONATE);
	if (Protocol::ADD_GUILD_EXP_TYPE_ITEM == donate_type)
	{
		role->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_GUILD_DONATE, donate_value, 0);
		role->GetRoleGoal()->CheckCond(COND_TYPE_GUILD_DONATE, donate_value, 0);
	}
}

void EventHandler::OnEnterGuildMonsterFB(Role *role, bool is_first)
{
	if (NULL == role)
	{
		return;
	}
}

void EventHandler::OnEnterChallengeFB(Role *role, int level, int layer)
{
	if (NULL == role)
	{
		return;
	}
}

void EventHandler::OnPassChallengeFB(Role *role, int level)
{
	if (NULL == role)
	{
		return;
	}
}

void EventHandler::OnPassStoryFB(Role *role, int fb_index)
{
	if (NULL == role) return;
}

void EventHandler::OnPassTowerDefendFB(Role *role, int level)
{
	if (NULL == role) return;
}

void EventHandler::OnPassFBExp(Role *role)
{
	if (NULL == role) return;
}

void EventHandler::OnEnterPhaseFB(Role *role)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnEnterPhaseFB();
}

void EventHandler::OnPassPhaseFB(Role *role, int fb_type)
{
	if (NULL == role) return;

	role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_PHASE_FB);
	role->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_PHASE_FB, 1, 0);
	role->GetRoleGoal()->CheckCond(COND_TYPE_PHASE_FB, 1, 0);
	role->GetMagicalPreciousManager()->AddConditionTimes(CONDITION_TYPE_PASS_PHASE_FB, 1);
}

void EventHandler::OnPassPataFB(Role *role)
{
	if (NULL == role) return;

	role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_PATA_FB);
	role->GetRoleGoal()->CheckCond(COND_TYPE_PATA_FB, 0, 0);
	role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_PATA_FB_LEVEL);
}

void EventHandler::OnPassRuneTowerFB(Role *role, int layer)
{
	if (NULL == role) return;

	role->GetRoleGoal()->CheckCond(COND_TYPE_RUNE_TOWER, 0, 0);
	role->GetTaskManager()->OnPassFB(FBManager::FBCT_RUNE_TOWER);
	role->GetTaskManager()->OnPassFBLayer(FBManager::FBCT_RUNE_TOWER);
	role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_RUNE_TOWER);
	role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_RUNETOWER_LEVEL);
}

void EventHandler::OnEnterNationalBoss(Role *role)
{
	if (NULL == role)
	{
		return;
	}
}

void EventHandler::OnCompleteDailyTask(Role *role, int complete_times)
{
	if (NULL == role)
	{
		return;
	}

	if (complete_times > 0)
	{
		int cur_complete_times = role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_COMMIT_DAILY_TASK_COUNT);

		role->GetDayCounter()->DayCountSet(DayCounter::DAYCOUNT_ID_COMMIT_DAILY_TASK_COUNT, cur_complete_times + complete_times);
		
		role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_DAILY_TASK, complete_times);

		role->GetRoleActivity()->OnCompleteDailyTask(complete_times);

		role->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_DAYLY_TASK, complete_times, 0);
		role->GetRoleGoal()->CheckCond(COND_TYPE_DAYLY_TASK, complete_times, 0);
		role->GetMagicalPreciousManager()->AddConditionTimes(CONDITION_TYPE_DAILY_TASK, complete_times);
	}
}

void EventHandler::OnCompleteGuildTask(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_GUILD_TASK_COMPLETE_COUNT);
	role->GetRoleActivity()->OnCompleteGuildTask();
	role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_GUILD_TASK);
	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_GUILD_FINISH_TASK);
	role->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_GUILD_TASK, 1, 0);
	role->GetRoleGoal()->CheckCond(COND_TYPE_GUILD_TASK, 1, 0);
	role->GetMagicalPreciousManager()->AddConditionTimes(CONDITION_TYPE_GUILD_TASK, 1);
}

void EventHandler::OnCompletePaohuanTask(Role *role, int complete_times)
{
	if (NULL == role)
	{
		return;
	}

	role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_MOJING_TASK, complete_times);
}

void EventHandler::OnAnswerQuestion(Role *role, int answer_times)
{
	if (NULL == role)
	{
		return;
	}

	if (answer_times > 0)
	{
		int cur_answer_times = role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_ANSWER_QUESTION_COUNT);

		role->GetDayCounter()->DayCountSet(DayCounter::DAYCOUNT_ID_ANSWER_QUESTION_COUNT, cur_answer_times + answer_times);

		{
			gamelog::g_log_roleactivity.printf(LL_INFO, "Question::Answer user[%d, %s], level[%d], answer_times[%d]", 
				role->GetUID(), role->GetName(), role->GetLevel(), role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_ANSWER_QUESTION_COUNT));
		}
	}
}

void EventHandler::OnBuyMonthCard(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	role->GetMonthCard()->OnBuyCard();
	WorldStatus::Instance().OnBuyMonthCard();
	role->GetRoleActivity()->SendOpenGameActivityInfo();
}

void EventHandler::OnLeaveGuild(Role *role, GuildID guild_id)
{
	if (NULL == role)
	{
		return;
	}
	
	role->GetTaskManager()->OnGuildTaskStateChange();
}

void EventHandler::OnJoinGuild(Role *role, GuildID guild_id)
{
	if (NULL == role)
	{
		return;
	}

	role->ReCalcAttr(CharIntAttrs::RECALC_REASON_GUILD);

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_JOIN_GUILD);
	role->GetTaskManager()->OnGuildTaskStateChange();
	role->GetRoleActivity()->OnJoinGuild(guild_id);

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_JOIN_GUILD);
}

void EventHandler::OnGatheXianJiu(Role *role)
{
	if (NULL == role)
	{
		return;
	}
}

void EventHandler::OnCompleteWaBao(Role *role)
{
	if (NULL == role) return;
	
	role->GetMagicalPreciousManager()->AddConditionTimes(CONDITION_TYPE_WABAO, 1);
}

void EventHandler::OnEnterTeamFB(Role *role)
{
	if (NULL == role)
	{
		return;
	}
}

void EventHandler::OnEnterChallengeField(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_1V1_FIELD);
}

void EventHandler::OnEnterZhanShenDian(Role *role)
{
	if (NULL == role)
	{
		return;
	}
}

void EventHandler::OnPassZhanshendian(Role *role, int level)
{
	if (NULL == role)
	{
		return;
	}
}

void EventHandler::OnCompleteJiLian(Role *role)
{
	if (NULL == role)
	{
		return;
	}
}

void EventHandler::OnCompleteCampTask(Role *role)
{
	if (NULL == role)
	{
		return;
	}
}

void EventHandler::OnCustomAvatarChange(Role *role)
{
	if (NULL == role)
	{
		return;
	}
}

void EventHandler::OnBuyTouzijihua(Role *role, int plan_type)
{
	if (NULL == role)
	{
		return;
	}
}

void EventHandler::OnFriendBless(Role *role)
{
	if (NULL == role)
	{
		return;
	}
}

void EventHandler::OnXianjianSoulAddExp(Role *role)
{
	if(NULL == role)
	{
		return;
	}
}

void EventHandler::OnXianjianSoulActive(Role *role)
{
	if(NULL == role)
	{
		return;
	}
}

void EventHandler::OnXianjianActive(Role *role)
{
	if(NULL == role)
	{
		return;
	}
}

void EventHandler::OnQingyuanPromoteLevel(Role *role)
{
	if(NULL == role)
	{
		return;
	}
}

void EventHandler::OnQingyuanUpQuality(Role *role)
{
	if(NULL == role)
	{
		return;
	}
}

void EventHandler::OnVipQifu(Role *role, int qifu_type, int qifu_times)
{
	if(NULL == role)
	{
		return;
	}

	role->GetRoleActivity()->OnVipQifu(qifu_type, qifu_times);
}

void EventHandler::OnSetSpecialAppearance(Role *role, int special_appearance_type)
{
	if (NULL == role)
	{
		return;
	}
}

void EventHandler::OnSetOtherSpecialAppearance(Role *role, int special_appearance_type)
{
	if (NULL == role)
	{
		return;
	}

	WorldEventManager::Instance().OnSetSpecialOtherAppearance(role, special_appearance_type);
}

void EventHandler::OnActiveDegreeComplete(Role *role,int active_degree_type)
{
	if (NULL == role)
	{
		return;
	}

	role->GetRoleActivity()->OnActiveDegreeComplete(active_degree_type);
}

void EventHandler::OnDivorce(Role *role)
{
	LoveContract * love_contract = GLOBAL_ROLE_MGR.GetLoveContract(role->GetUID());
	if (NULL != love_contract)
	{
		love_contract->OnDivorce();
	}

	CoupleRankManager::Instance().OnDivorce(role);

	role->GetBaby()->OnDivorce();
}

void EventHandler::OnMarry(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	MarriageSeekingManager::Instance().OnMarry(role);
	TuodanManager::Instance().OnMarry(role);
	role->GetRoleGoal()->CheckCond(COND_TYPE_TUO_DAN, 0, 0);

	LoveContract * love_contract = GLOBAL_ROLE_MGR.GetLoveContract(role->GetUID());
	if (NULL == love_contract) return;
	love_contract->OnMarry();
}

void EventHandler::OnRaProposeSucc(Role *role, Role *target_role, int hunli_type)
{
	if (NULL == role || NULL == target_role)
	{
		return;
	}

	role->GetRoleActivity()->OnMarry(target_role, hunli_type);		//target 指的是被求婚者
}

void EventHandler::OnEnterYiZhanDaoDi(Role *role)
{
	if (NULL == role) return;

	gamelog::g_log_function_stats.printf(LL_INFO, "[Join][user[%s %d] type:YiZhanDaoDi times:1]", role->GetName(), UidToInt(role->GetUserId()));
}

void EventHandler::OnJoinTeam(Role *role)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_ADD_TEAM);

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_JOIN_TEAM);
	role->GetFBTowerDefend()->OnJoinTeam();
}

void EventHandler::OnLeaveTeam(Role *role)
{
	if (NULL == role) return;

	role->GetFBTowerDefend()->OnLeaveTeam();
}

void EventHandler::OnChangeSex(Role *role, int from_sex)
{
	if (NULL == role || from_sex == role->GetSex()) return;

	MarriageSeekingManager::Instance().OnChangeSex(role);
	TopRanker::Instance().OnRoleChangeSex(role, from_sex, role->GetSex());
}

void EventHandler::OnPersonRankSnapshot(int old_top_uid_list[PERSON_RANK_TYPE_MAX], int new_top_uid_list[PERSON_RANK_TYPE_MAX])
{
	RandActivityManager::Instance().OnPersonRankSnapshot(old_top_uid_list, new_top_uid_list);
}

void EventHandler::OnKillRoleShadow(Role *role, RoleShadow *role_shadow)
{
	if (NULL == role || NULL == role_shadow)
	{
		return;
	}

	if (ROLE_SHADOW_TYPE_ROLE_BOSS == role_shadow->GetRoleShadowType())
	{
		RoleBossManager::Instance().OnKillRoleShadow(role, role_shadow);
	}

	if (ROLE_SHADOW_TYPE_CAMPDEFEND == role_shadow->GetRoleShadowType())
	{
		CampDefendMgr::Instance().OnDiaoXiangDie(role, role_shadow);
	}
}

void EventHandler::OnChangeXianmengzhanWiner(int old_winer, int new_winer)
{
	//CombineServerActivityManager::Instance().OnChangeXianmengzhanWiner(old_winer, new_winer);
}

void EventHandler::OnChangeGongchengzhanWiner(int old_winer, int new_winer)
{
	CombineServerActivityManager::Instance().OnChangeGongchengzhanWiner(old_winer, new_winer);
}

void EventHandler::OnEffectHpStoreBroken(Character *cha, ObjID deliverer, UInt16 product_id, char product_method)
{
	if (NULL == cha) return;
}

void EventHandler::OnAddChengJiu(Role *role, int old_chengjiu, int new_chengjiu)
{
	if (NULL == role) return;

	if (new_chengjiu > old_chengjiu)
	{
		role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_CHENGJIU_TITLE);
	}
}

void EventHandler::OnAddAllCoin(Role *role, Int64 old_all_coin, Int64 new_allcoin)
{
	if (NULL == role) return;
}

void EventHandler::OnUpSkillLevel(Role *role, int skill_id, int old_level, int new_level, int total_skill_level)
{
	if (NULL == role) return;

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_SKILL_TOTAL_LEVEL, total_skill_level);
}

void EventHandler::OnUpXianJieLevel(Role *role, int old_level, int new_level)
{
	if (NULL == role) return;
}

void EventHandler::OnUpChengJiuTitleLevel(Role *role, int old_level, int new_level)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_CHENGJIU_TITLE);
	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_CHENGJIU_TITLE, new_level);
	role->GetRoleGoal()->CheckCond(COND_TYPE_CHENG_JIU_LEVEL, 0, 0);
}

void EventHandler::OnAccountTotalLoginDayCountChange(Role *role, int day_count)
{
	if (NULL == role) return;

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_LOGIN_LAST_DAY, day_count);
}

void EventHandler::OnWingUpgrade(Role *role, int old_jie, int new_jie)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_WING_UPGRADE);

	if (new_jie > old_jie && new_jie > 0 && new_jie < MAX_UPGRADE_RECORD_COUNT)
	{
		WorldStatus::Instance().GetCommonData().total_upgrade_wing_record_list[new_jie]++;
	}

	if (new_jie > old_jie)
	{
		role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_WING_GRADE);
		role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_WING_JIE_CHANGE, new_jie);
		role->GetRoleGoal()->CheckCond(COND_TYPE_UPGRADE_WING, 0, 0);
		role->GetFamousMan()->OnCheckFamousMan(FAMOUS_MAN_WING_GRADE, new_jie);
		role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_WING_GRADE);
		JinjiesysFuncHelper::Instance().OnUpgrade(role, JINJIE_TYPE_WING, old_jie, new_jie);
	}

	role->GetRoleActivity()->OnWingUpgrade(old_jie, new_jie);
}

void EventHandler::OnHaloUpgrade(Role *role, int old_jie, int new_jie)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_HALO_UPGRADE);
	role->GetRoleActivity()->OnHaloUpgrade(old_jie, new_jie);
	role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_HALO_GRADE);
	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_GUANG_HUAN_LEVEL, new_jie);
	role->GetRoleGoal()->CheckCond(COND_TYPE_UPGRADE_HALO, 0, 0);
	role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_HALO_GRADE);
	JinjiesysFuncHelper::Instance().OnUpgrade(role, JINJIE_TYPE_HALO, old_jie, new_jie);
}

void EventHandler::OnShengongUpgrade(Role *role, int old_jie, int new_jie)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_SHENGONG_UPGRADE);
	role->GetRoleActivity()->OnShengongUpgrade(old_jie, new_jie);
	role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_SHENGONG_GRADE);

	if (new_jie < MAX_UPGRADE_RECORD_COUNT)
	{
		WorldStatus::Instance().GetCommonData().total_upgrade_shengong_record_list[new_jie]++;
	}

	if (new_jie > old_jie)
	{
		role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_SHEN_GONG_LEVEL, new_jie);
		role->GetRoleGoal()->CheckCond(COND_TYPE_UPGRADE_SHENGONG, 0, 0);
		role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_SHENGONG_GRADE);
		JinjiesysFuncHelper::Instance().OnUpgrade(role, JINJIE_TYPE_SHENGONG, old_jie, new_jie);
	}
}

void EventHandler::OnShenyiUpgrade(Role *role, int old_jie, int new_jie)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_SHENYI_UPGRADE);
	role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_SHENYI_GRADE);
	role->GetRoleActivity()->OnShenyiUpgrade(old_jie, new_jie);

	if (new_jie < MAX_UPGRADE_RECORD_COUNT)
	{
		WorldStatus::Instance().GetCommonData().total_upgrade_shenyi_record_list[new_jie]++;
	}

	if (new_jie > old_jie)
	{
		role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_SHEN_WING_LEVEL, new_jie);
		role->GetRoleGoal()->CheckCond(COND_TYPE_UPGRADE_SHENYI, 0, 0);
		role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_SHENYI_GRADE);
		JinjiesysFuncHelper::Instance().OnUpgrade(role, JINJIE_TYPE_SHENYI, old_jie, new_jie);
	}
}

void EventHandler::OnFootprintUpgrade(Role *role, int old_jie, int new_jie)
{
	if (NULL == role) return;

	if (new_jie < MAX_UPGRADE_RECORD_COUNT)
	{
		WorldStatus::Instance().GetCommonData().total_upgrade_footprint_record_list[new_jie]++;
	}

	role->GetRoleActivity()->OnFootPrintUpgrade(old_jie, new_jie);
	role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_FOOTPRINT_GRADE);

	if (new_jie > old_jie)
	{
		role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_FOOTPRINT_LEVEL, new_jie);
		role->GetRoleGoal()->CheckCond(COND_TYPE_UPGRADE_FOOTPRINT, 0, 0);
		role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_FOOTPRINT_GRADE);
		JinjiesysFuncHelper::Instance().OnUpgrade(role, JINJIE_TYPE_FOOTPRINT, old_jie, new_jie);
	}
}

void EventHandler::OnPutOnJinglingCount(Role *role, int old_count, int new_count)
{
	if (NULL == role || old_count >= new_count) return;

	role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_PUT_JINLING_COUNT);

	role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_COLLECT_JINGLING);
}

void EventHandler::OnPataFBPassLevel(Role *role, int old_level, int new_level)
{
	if (NULL == role || old_level >= new_level) return;

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_PATA_PASS_LEVEL, new_level);
	role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_PATA_FB_LEVEL);
	role->GetFamousMan()->OnCheckFamousMan(FAMOUS_MAN_TOWER_LEVEL, new_level);
}

void EventHandler::OnPataFBNewPassLevel(Role *role, int old_level, int new_level)
{
	if (NULL == role || old_level >= new_level) return;

	role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_PATA_FB_NEW_LEVEL);
	//role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_PATA_PASS_LEVEL, new_level);
	//role->GetFamousMan()->OnCheckFamousMan(FAMOUS_MAN_TOWER_LEVEL, new_level);
}


void EventHandler::OnExpFBPassWave(Role *role, int old_wave, int new_wave)
{
	if (NULL == role || old_wave >= new_wave) return;
}


void EventHandler::OnRecycleItem(Role *role, ItemID item_id)
{
	if (NULL == role || item_id <= 0) return;

	//装备回收
	{
		const Equipment* equip_item = (const Equipment *)ITEMPOOL->GetItem(item_id);
		if (NULL == equip_item || ItemBase::I_TYPE_EQUIPMENT != equip_item->GetItemType())
		{
			return;
		}

		if (equip_item->GetEquipType() < Equipment::E_TYPE_MIN || equip_item->GetEquipType() >= Equipment::E_TYPE_MAX)
		{
			return;
		}

		role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_EQUIP_RECYCLE);
		role->GetRoleGoal()->CheckCond(COND_TYPE_RECYCL_EQUIP, 1, 0);
	}
}

void EventHandler::OnLieMingChouHun(Role *role)
{
	if (NULL == role) return;
	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_LIEMING_CHOUHUN);
}

void EventHandler::OnLieMingHunAddExp(Role *role)
{
	if (NULL == role) return;
	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_LIEMING_HUN_ADD_EXP);
}

void EventHandler::OnInlayStone(Role *role, ItemID item_id)
{
	if (NULL == role) return;
	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_INLAY_STONE);

	role->GetRoleGoal()->CheckCond(COND_TYPE_TOTAL_STONE, 0, 0);
	role->GetRoleGoal()->CheckCond(COND_TYPE_STONE, 0, 0);
	role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_INLAY_STONE);
}

void EventHandler::OnUplevelstone(Role *role)
{
	if (NULL == role) return;

	role->GetRoleGoal()->CheckCond(COND_TYPE_TOTAL_STONE, 0, 0);
	role->GetRoleGoal()->CheckCond(COND_TYPE_STONE, 0, 0);
}

void EventHandler::OnJingLingUpLevel(Role *role, ItemID item_id, int to_level)
{
	if (NULL == role) return;
	role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_JINGLING_MAX_LEVEL);
	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_ZHUANGBEI_JINGLING_LEVEL, to_level);
	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_JINGLING_UP_LEVEL);
}

void EventHandler::OnJingLingWuxingUpLevel(Role *role, int to_level)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_JINGLING_WUXING_UP_LEVEL);
}

void EventHandler::OnDestroyTeam(int team_index)
{
	MiGongXianFuMgr::Instance().OnDestroyTeam(team_index);
}

void EventHandler::OnGatherBonfire(Role *role)
{
	if (NULL == role) return;
}

void EventHandler::OnShenZhuangJinJie(Role *role)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_SZ_JINJIE);
}

void EventHandler::OnShenZhuangShenZhu(Role *role)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_SZ_SHENZHU);
}

void EventHandler::OnJingLingFeiSheng(Role *role)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_JL_FEISHENG);
}

void EventHandler::OnJingLingEquipmentStrength(Role *role)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_JL_ZHUANGBEI);
}

void EventHandler::OnJingLingPuton(Role *role, int level)
{
	if (NULL == role) return;

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_ZHUANGBEI_JINGLING_LEVEL, level);
}

void EventHandler::OnEnterCrossTeamFb(Role *role)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnEnterCrossTeamFb();
	role->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_CROSS_TEAM_FB, 1, 0);
	role->GetRoleGoal()->CheckCond(COND_TYPE_CROSS_TEAM_FB, 1, 0);
}

void EventHandler::OnEnterTeamFb(Role *role)
{
	if (NULL == role) return;
	role->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_CROSS_TEAM_FB, 1, 0);
	role->GetRoleGoal()->CheckCond(COND_TYPE_CROSS_TEAM_FB, 1, 0);
}

void EventHandler::OnPassTeamFb(Role *role, int fb_type, int mode)
{
	if (NULL == role) return;
	//role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_TEAM_FB);
	RoleOtherFunc::CheckTeamFbAssistReward(role, fb_type, mode);
}

void EventHandler::OnEnterCross1v1(Role *role)
{
	if (NULL == role) return;

	role->GetRoleActivity()->OnEnterCross1v1();
	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_CROSS_1V1);
}

void EventHandler::OnCompleteCrossFB(Role *role)
{
	if (NULL == role) return;
}

void EventHandler::OnOpenGuildBox(Role *role)
{
	if (NULL == role) return;

	role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_GUILD_BOX);
	role->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_GUILD_BOX_DIG, 1, 0);
	role->GetRoleGoal()->CheckCond(COND_TYPE_GUILD_BOX_DIG, 1, 0);
	role->GetMagicalPreciousManager()->AddConditionTimes(CONDITION_TYPE_OPEN_GUILD_BOX, 1);
}

void EventHandler::OnFetchGuildBox(Role *role)
{
	if (NULL == role) return;

	role->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_GUILD_BOX_OPEN, 1, 0);
	role->GetRoleGoal()->CheckCond(COND_TYPE_GUILD_BOX_OPEN, 1, 0);
}

void EventHandler::OnUplevelZhiBao(Role *role, int level)
{
	if (NULL == role) return;

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_FABAO_LEVEL, level);
	role->GetRoleGoal()->CheckCond(COND_TYPE_ZHI_BAO_LEVEL, 0, 0);
}

void EventHandler::OnXiuLuoTaKill(Role *role)
{
	if (NULL == role) return;

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_XLT_KILL_ROLE);
}

void EventHandler::OnGongChengZhanWin(Role *role)
{
	if (NULL == role) return;

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_GCZ_WIN_TIMES);
}

void EventHandler::OnCoss1v1FightResult(Role *role, bool is_win)
{
	if (NULL == role) return;
	
	if (is_win)
	{
		role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_1V1_WIN_TIMES);
	}
}

void EventHandler::OnPutEquipInGuild(Role *role)
{
	if (NULL == role) return;

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_GUILD_DONATION_EQU);
	role->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_GUILD_STORAGE, 1, 0);
	role->GetRoleGoal()->CheckCond(COND_TYPE_GUILD_STORAGE, 1, 0);
}

void EventHandler::OnPutTerritorWarKillTa(Role *role)
{
	if (NULL == role) return;

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_LTZ_SKILL_TA);
}

void EventHandler::OnKillRole(Role *dead, Role *killer)
{
	if (NULL == dead || NULL == killer) return;
	
	killer->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_SKILL_ROLE);

	if (GLOBALCONFIG->IsRedNameColor(dead->GetEvil()))
	{
		killer->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_SKILL_RED_NAME_ROLE);
	}
}

void EventHandler::OnActiveMoJie(Role *role, int mojie_itemid)
{
	if (NULL == role) return;
	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_ACTIVITE_MOJIE, mojie_itemid);
}

void EventHandler::OnActiveXiannv(Role *role, int xiannv_itemid)
{
	if (NULL == role) return;
	
	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_ACTIVITE_NVSHEN, xiannv_itemid);
	role->GetRoleGoal()->CheckCond(COND_TYPE_ACTIVE_XIANNV, 0, 0);
	role->GetFamousMan()->OnCheckFamousMan(FAMOUS_MAN_ACTIVE_XIANNV, xiannv_itemid);
	role->GetTaskManager()->OnCheckSatisfyStatus(TASK_SATISFY_STATUS_TYPE_ACTIVE_XIANNV);
}

void EventHandler::OnXunzhangUpLevel(Role *role, int total_level)
{
	if (NULL == role) return;

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_XUN_ZHANG_TOTLE_LEVEL, total_level);
	role->GetRoleGoal()->CheckCond(COND_TYPE_XUN_ZHANG_LEVEL, total_level, 0);
}

void EventHandler::OnKillGuildBoss(Role *role)
{
	if (NULL == role) return;

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_SKILL_GUILD_BOSS);
}

void EventHandler::OnChestShop(Role *role, int shop_type, int item_id)
{	
	if (NULL == role) return;

	if (CHEST_SHOP_TYPE_EQUIP == shop_type)
	{
		
	}
	else if(CHEST_SHOP_TYPE_JINGLING == shop_type)
	{
		role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_LIEQU_JINGLING_TOTAL);
		role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_LIEQU_JINGLING, item_id);
	}
}

void EventHandler::OnUpdateTuodan(Role *role)
{
	if (NULL == role) return;

	role->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_TUO_DAN, 1, 0);
	role->GetRoleGoal()->CheckCond(COND_TYPE_TUO_DAN, 1, 0);
}

void EventHandler::OnXiannvUplevelZizhi(Role *role, int level)
{
	if (NULL == role) return;

	role->GetChengJiuMgr()->OnChengJiuCondition(CJ_CONDITION_NVSHEN_LEVEL, level);
	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_XIANNV_UP_ZIZHI);
}

void EventHandler::OnRuneUplevel(Role *role, int level)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_RUNE_UP_LEVEL);
}

void EventHandler::OnUplevelShenBing(Role *role, int level)
{

}

void EventHandler::OnHotspringJoin(Role *role)
{
	if (NULL == role) return;

	role->GetMagicalPreciousManager()->AddConditionTimes(CONDITION_TYPE_HOTSPRING_JOIN, 1);

}

void EventHandler::OnHotspringAnswerRight(Role *role)
{
	if (NULL == role) return;

	role->GetMagicalPreciousManager()->AddConditionTimes(CONDITION_TYPE_HOTSPRING_ANSWER_RIGHT, 1);
}

void EventHandler::OnMillionaireGatherBox(Role *role)
{
	if (NULL == role) return;

	role->GetMagicalPreciousManager()->AddConditionTimes(CONDITION_TYPE_MILLIONAIRE_BOX, 1);
}

void EventHandler::OnWanglingFinishTask(Role *role)
{
	if (NULL == role) return;

}

void EventHandler::OnTianjiangcaibaoFinishTask(Role *role)
{
	if (NULL == role) return;

	role->GetMagicalPreciousManager()->AddConditionTimes(CONDITION_TYPE_TIANJIANGCAIBAO_TASK, 1);
}

void EventHandler::OnShuijingFinishTask(Role *role)
{
	if (NULL == role) return;

	role->GetMagicalPreciousManager()->AddConditionTimes(CONDITION_TYPE_SHUIJING_TASK, 1);
}

void EventHandler::OnChatOnWorldChannel(Role *role)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnDoOperator(TASK_OPERATOR_TYPE_CHAT_ON_WORLD_CHANNEL);
}

void EventHandler::OnPassFbTuitu(Role *role)
{
	if (NULL == role) return;

	role->GetTaskManager()->OnCheckSatisfyStatus(TASK_STATIFY_STATUS_TYPE_TUIFU_NORMAL_FB);
	role->GetTaskManager()->OnCheckSatisfyStatus(TASK_STATIFY_STATUS_TYPE_TUIFU_HARD_FB);
}

void EventHandler::OnJinglingAdvantageGather(Role *role, int times)
{
	if (NULL == role)
	{
		return;
	}

	role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_JINGLING_ADVANTAGE_TIMES, times);
}

void EventHandler::OnGreteSoldierUpGrade(Role *role, int seq, int to_grade)
{
	if (NULL == role)
	{
		return;
	}

	role->GetTalent()->OnCheckOpenTalentGrid(seq, to_grade);
	role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_ACTIVE_GREATE_SOLDIER);
}

void EventHandler::OnGreateSoldierUpLevel(Role *role, int old_level, int to_level)
{
	if (NULL == role)
	{
		return;
	}

}

void EventHandler::OnForbidRoleChat(Role *role)
{
	if (nullptr == role) return;

	ChatManager::Instance().OnChatForbidRole(role);
}

void EventHandler::OnJoinFishingActivity(Role *role)
{
	if (nullptr == role) return;

	role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_JOIN_FISHING);
	role->GetWelfare()->OnJoinActivity(ACTIVITY_FIND_TYPE_FISHING);
}

void EventHandler::OnUseTitleCard(Role *role, int item_id, int num)
{
	if (nullptr == role) return;

	role->GetRuneSystem()->UseRuneSmallTargetTitleCard(item_id, num);
	role->GetXiannvManager()->UseXiannvSmallTargetTitleCard(item_id, num);
}