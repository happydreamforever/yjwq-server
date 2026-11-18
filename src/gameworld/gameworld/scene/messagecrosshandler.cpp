#include "scene/scenemanager.h"
#include "servercommon/internalprotocal/crossgameprotocal.h"
#include "global/cross/crossusershadow.hpp"
#include "global/cross/crossuserregister.hpp"
#include "world.h"
#include "obj/character/role.h"
#include "scene/activityshadow/activityshadow.hpp"
#include "servercommon/serverconfig/crossxiuluotowercommonconfig.hpp"
#include "servercommon/string/gameworldstr.h"
#include "other/route/mailroute.hpp"
#include "effect/skilleffect/effectbuff.hpp"
#include "scene/scene.h"
#include "scene/speciallogic/worldspecial/specialcrossboss.hpp"
#include "other/queryhandler/queryhandler.hpp"
#include "global/cross/crossmanager.h"
#include "other/rank/crosspersonrankshadow.hpp"
#include "servercommon/serverconfig/cross1v1commonconfig.hpp"
#include "servercommon/errornum.h"
#include "servercommon/serverconfig/localconfig.hpp"
#include "speciallogic/worldspecial/specialcross1v1.hpp"
#include "speciallogic/worldspecial/specialcrossmultiuserchallenge.hpp"
#include "speciallogic/worldspecial/specialcrossguildbattle.hpp"
#include "servercommon/serverconfig/crossconfig.hpp"
#include "global/cross/crossactivity/crossrecordmanager.hpp"
#include "servercommon/serverconfig/crossmultiuserchallengeconfig.hpp"
#include "speciallogic/worldspecial/specialcrosstianjiangboss.hpp"
#include "speciallogic/worldspecial/specialcrossshenwuboss.hpp"
#include "other/cross/crossroute.hpp"
#include "global/usercache/usercache.hpp"
#include "config/logicconfigmanager.hpp"
#include "config/crossteamfbconfig.hpp"
#include "config/crossrankweekrewardconfig.hpp"
#include "item/itempool.h"
#include "servercommon/serverconfig/crosstuanzhanconfig.hpp"
#include "servercommon/serverconfig/crosspastureconfig.hpp"
#include "servercommon/serverconfig/crossbossconfig.hpp"
#include "servercommon/serverconfig/crosshotspringconfig.hpp"
#include "servercommon/string/crossstr.h"
#include "servercommon/serverconfig/crossshuijingconfig.hpp"
#include "servercommon/serverconfig/crossguildbattleconfig.hpp"
#include "servercommon/serverconfig/crosstianjiangbossconfig.hpp"
#include "servercommon/serverconfig/crossshenwubossconfig.hpp"
#include "gameworld/internalcomm.h"
#include "other/cross/rolecross.h"
#include "global/crossrandactivity/crossramanagerlocal.hpp"
#include "scene/generater/monstergenerater.h"
#include "servercommon/serverconfig/crossfishingconfig.hpp"
#include "servercommon/serverconfig/crossconfig.hpp"
#include "global/randactivity/impl/randactivitylimittimerebate.hpp"
#include "protocal/msgfb.h"
#include "gameworld/global/bossfamily/bossfamilymanager.hpp"
#include "global/mail/mailmanager.hpp"
#include "global/worldstatus/worldstatus.hpp"
#include "servercommon/serverconfig/crossminingconfig.hpp"
#include "gameworld/chat/chatmanager.h"

void SceneManager::InitCrossHandler()
{
	memset(m_on_cross_handler, 0, sizeof(m_on_cross_handler));

	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_SYNC_CROSS_USER - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnSyncCrossUser;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_SAVE_CROSS_ROLE_INFO - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnSaveCrossRoleInfo;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_START_CROSS_ACK - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnStartCrossAck;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_USER_MSG - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossUserMsg;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_ALL_USER_MSG - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossAllUserMsg;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_SYNC_CROSS_ACTIVITY_STATUS - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossSyncActivityStatus;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_XIULUOTA_GOTO_SCENE - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossXiuluoTowerGotoScene;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_SYNC_XIULUOTOWER_USER_RESULT - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnSyncXiuluotaUserResult;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_KILL_USER - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnKickCrossUser;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_GET_ROLE_INFO_REQUEST - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossGetRoleInfoRequest;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_HELLO - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossHello;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_SYNC_CROSS_PERSON_RANK_TITLE_INFO - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossSyncTitleInfo;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_1V1_GOTO_SCENE - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossGame1V1GotoScene;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_1V1_SYNC_MATCH_INFO - crossgameprotocal::MT_CROSS_GAME_BEGIN] =  &SceneManager::OnSyncCross1v1MatchInfo;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_UPDATE_CROSS_RECORD - crossgameprotocal::MT_CROSS_GAME_BEGIN] =  &SceneManager::OnCrossGameUpdateCrossRecord;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_SYNC_ROLE_DATA - crossgameprotocal::MT_CROSS_GAME_BEGIN] =  &SceneManager::OnCrossGameSyncRoleData;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_CHANNEL_CHAT - crossgameprotocal::MT_CROSS_GAME_BEGIN] =  &SceneManager::OnCrossGameChannelChat;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_RANK_INFO_REQ - crossgameprotocal::MT_CROSS_GAME_BEGIN] =  &SceneManager::OnCrossGameRankInfoReq;
	m_on_cross_handler[crossgameprotocal::MT_SYNC_CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE - crossgameprotocal::MT_CROSS_GAME_BEGIN] =  &SceneManager::OnSyncCrossMultiuserChallengeMatchingState;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_MULTIUSER_CHALLENGE_GOTO_SCENE- crossgameprotocal::MT_CROSS_GAME_BEGIN] =  &SceneManager::OnCrossGameMultiuserChallengeGotoScene;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_MULTIUSER_CHALLENGE_START_MATCH- crossgameprotocal::MT_CROSS_GAME_BEGIN] =  &SceneManager::OnCrossMultiuserChallengeStartMatch;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_MULTIUSER_CHALLENGE_SCORE_RANK_REWARD- crossgameprotocal::MT_CROSS_GAME_BEGIN] =  &SceneManager::OnCrossGlobalMultiuserChallengeScoreRankReward;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_RANK_WEEK_REWARD_COMMAND - crossgameprotocal::MT_CROSS_GAME_BEGIN] =  &SceneManager::OncrossGameRankWeekRewardCommand;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_TUANZHAN_GOTO_SCENE - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossTuanzhanGotoScene;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_CROSS_ACTIVITY_GOTO_SCENE - crossgameprotocal::MT_CROSS_GAME_BEGIN] =  &SceneManager::OnCrossActivityGotoScene;
	m_on_cross_handler[crossgameprotocal::MT_GAME_GAME_BOSS_CREATE_BOSS_BROADCAST - crossgameprotocal::MT_CROSS_GAME_BEGIN] =  &SceneManager::OnCrossBossCreateBossBroadcast;
	m_on_cross_handler[crossgameprotocal::MT_GAME_GAME_BOSS_INFO_REQ - crossgameprotocal::MT_CROSS_GAME_BEGIN] =  &SceneManager::OnCrossBossBossInfoReq;
	m_on_cross_handler[crossgameprotocal::MT_SYNC_CROSS_TEAM_FB_USER_INFO - crossgameprotocal::MT_CROSS_GAME_BEGIN] =  &SceneManager::OnSyncCrossTeamFBUserInfo;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_SEND_MAIL_TO_USER - crossgameprotocal::MT_CROSS_GAME_BEGIN] =  &SceneManager::OnCrossGameSendMailToUser;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_GUILD_BATTLE_INFO_SYNC - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossGuildBattleInfoSync;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_GET_GUILD_BATTLE_RANK_LOG_RESP - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossGuildBattleGetRankInfoResp;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_GET_GUILD_BATTLE_BOSS_INFO_REQ - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossGuildBattleGetBossInfoResp;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_GET_GUILD_BATTLE_MONSTER_INFO_REQ - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossGuildBattleGetMonsterInfoResp;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_GUILD_BATTLE_SPECIAL_TIME_NOTICE - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossGuildBattleSpecialTimeNotice;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_SYNC_CROSS_RAND_ACTIVITY_DATA - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossGameSyncCrossRandActivityData;
	m_on_cross_handler[crossgameprotocal::MT_HIDDEN_SYNC_TO_GAME - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnHiddenSyncToGame;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_CROSS_TIANJIANG_BOSS_INFO_SYNC - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnSyncCrossTianjiangBossInfo;
	m_on_cross_handler[crossgameprotocal::MT_GAME_CROSS_SYNC_TIANJIANG_BOSS_STATUS_INFO_REQ - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnGetCrossTianjiangBossStatusInfo;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_CROSS_SHENWU_BOSS_INFO_SYNC - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnSyncCrossShenwuBossInfo;
	m_on_cross_handler[crossgameprotocal::MT_GAME_CROSS_SYNC_SHENWU_BOSS_STATUS_INFO_REQ - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnGetCrossShenwuBossStatusInfo;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_CROSS_SHENWU_BOSS_ENTER_NOTICE - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossShenwuBossCanEnterNotice;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_CROSS_COMMON_BOSS_INFO_CHANGE - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossCommonBossInfoChange;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_CROSS_COMMON_BOSS_SYNC_INFO_REQ - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnSyncCrossCommonBossInfoReq;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_CROSS_COMMON_BOSS_SYNC_INFO - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnSyncCrossCommonBossInfo;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_MINING_INFO_SYNC - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossMiningInfoSync;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_FISHING_INFO_SYNC - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossFishingInfoSync;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_SYNC_WORLD_STATUS_INFO - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossSyncWorldStutsInfo;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_FORBID_TALK - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossForbidRoleTalk;
	m_on_cross_handler[crossgameprotocal::MT_CROSS_GAME_SINGLE_CHAT - crossgameprotocal::MT_CROSS_GAME_BEGIN] = &SceneManager::OnCrossGameSingleChat;
}

void SceneManager::OnSyncCrossUser(const char *data, int length)
{
	crossgameprotocal::CrossGameSyncCrossUser *cgscu = (crossgameprotocal::CrossGameSyncCrossUser *)data;
	CrossUserShadow::Instance().OnSyncCrossUser(cgscu);
}

void SceneManager::OnSaveCrossRoleInfo(const char *data, int length)
{
	static crossgameprotocal::CrossGameSaveCrossRoleInfo complete_cgscri;
	if (length <= (int)sizeof(complete_cgscri) - (int)sizeof(complete_cgscri.role_cross_param_data) || length > (int)sizeof(complete_cgscri)) return;

	memcpy(&complete_cgscri, data, length);

	crossgameprotocal::CrossGameSaveCrossRoleInfo *cgscri = &complete_cgscri;
	cgscri->original_username[sizeof(GameName) - 1] = 0;
	cgscri->pname[sizeof(PlatName) - 1] = 0;

	CrossUserRegister::Instance().OnSaveCrossRoleInfo(cgscri);
}

void SceneManager::OnStartCrossAck(const char *msg, int length)
{
	crossgameprotocal::CrossGameStartCrossAck *cgsca = (crossgameprotocal::CrossGameStartCrossAck *)msg;
	cgsca->login_server_ip[sizeof(cgsca->login_server_ip) - 1] = 0;
	cgsca->pname[sizeof(cgsca->pname) - 1] = 0;

	Role *role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(cgsca->original_uid));
	if (NULL == role) return;

	role->GetRoleCross()->OnStartCrossAck(cgsca);
}

void SceneManager::OnCrossUserMsg(const char *msg, int length)
{
	if (length <= (int)sizeof(crossgameprotocal::CrossGameUserMsg)) return;

	crossgameprotocal::CrossGameUserMsg *cross_user_msg = (crossgameprotocal::CrossGameUserMsg *)msg;

	Role *receiver_user = this->GetRole(IntToUid(cross_user_msg->uid));	
	if (NULL == receiver_user) return;

	EngineAdapter::Instance().NetSend(receiver_user->GetNetId(), msg + sizeof(crossgameprotocal::CrossGameUserMsg), 
		length - sizeof(crossgameprotocal::CrossGameUserMsg));
}

void SceneManager::OnCrossAllUserMsg(const char *msg, int length)
{
	if (length <= (int)sizeof(crossgameprotocal::CrossGameAllUserMsg)) return;

	crossgameprotocal::CrossGameAllUserMsg *cross_all_user_msg = (crossgameprotocal::CrossGameAllUserMsg *)msg;

	if (CROSS_ACTIVITY_TYPE_INVALID != cross_all_user_msg->cross_activity_type)
	{
		CrossUserRegister::Instance().SendToAllCrossUser(msg + sizeof(crossgameprotocal::CrossGameAllUserMsg), length - sizeof(crossgameprotocal::CrossGameAllUserMsg), cross_all_user_msg->cross_activity_type);
	}
	else
	{
		World::GetInstWorld()->SendToAllGateway(msg + sizeof(crossgameprotocal::CrossGameAllUserMsg), length - sizeof(crossgameprotocal::CrossGameAllUserMsg));
	}
}

void SceneManager::OnCrossSyncActivityStatus(const char *data, int length)
{
	crossgameprotocal::CrossGameSyncActivityStatus *cgsas = (crossgameprotocal::CrossGameSyncActivityStatus *)data;

	ActivityShadow::Instance().OnSyncCrossActivityStatus(cgsas);
}

void SceneManager::OnCrossXiuluoTowerGotoScene(const char *data, int length)
{
	if (!CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	crossgameprotocal::CrossGameXiuluotaGotoScene *cgsas = (crossgameprotocal::CrossGameXiuluotaGotoScene *)data;

	UserID user_id = IntToUid(cgsas->cross_uid);
	if (!IsCrossUser(user_id)) 
	{
		return;
	}

	if (CROSS_ACTIVITY_TYPE_CROSS_XIULUO_TOWER != GetCrossUserCrossActivityType(user_id))
	{
		return;
	}

	Role *role = World::GetInstWorld()->GetSceneManager()->GetRole(user_id);
	if (NULL == role) return;

	CrossXiuluoTowerUser *user = ActivityShadow::Instance().GetCrossXiuluoTowerUser(UniqueUserIDToLongLong(role->GetRoleCross()->GetCrossOriginalUniqueUserID()));
	if (NULL != user)
	{
		user->sex = role->GetSex();
		user->prof = role->GetProf();
		user->camp = role->GetCamp();
		user->level = role->GetLevel();
		role->GetName(user->user_name);

		if (user->cur_layer > 0)
		{
			-- user->cur_layer;
			user->cur_layer_kill_count = 0;
			user->not_drop_layer_count = 0;
			user->immediate_realive_count = 0;
		}

		Posi enter_pos;
		int scene_id = CrossXiuluoTowerCommonConfig::Instance().GetLayerSceneId(user->cur_layer, &enter_pos);

		World::GetInstWorld()->GetSceneManager()->GoTo(role, scene_id, CROSS_ACTIVITY_XIULUO_TOWER_SCENE_KEY, enter_pos);
	}
}

void SceneManager::OnSyncXiuluotaUserResult(const char *data, int length)
{
	crossgameprotocal::CrossGameSyncXiuluoTowerUserResult *cgsxltur = (crossgameprotocal::CrossGameSyncXiuluoTowerUserResult *)data;

	UserID user_id = LongLongToUniqueUserID(cgsxltur->uuid).user_id;

	gamelog::g_log_cross.printf(LL_INFO, "CrossXiuluota ActivityResult uid %d, max_layer %d, rank_pos %d, kill_role_count %d, kill_boss_count %d, user_level %d, reward_cross_honor %d", 
		UidToInt(user_id), cgsxltur->max_layer, cgsxltur->rank_pos, cgsxltur->kill_role_count, cgsxltur->kill_boss_count, cgsxltur->user_level, cgsxltur->reward_cross_honor);

	if (cgsxltur->rank_pos <= 0)
	{
		return;
	}

	static MailContentParam mail_content_param; mail_content_param.Reset();

	CrossXiuluoTowerRankRewardCfg::LevelRewardCfg *reward_cfg = CrossXiuluoTowerCommonConfig::Instance().GetRankRewardItem(cgsxltur->rank_pos, cgsxltur->user_level);
	if (NULL != reward_cfg)
	{
		mail_content_param.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_CROSS_HONOR] += reward_cfg->reward_honor;
		mail_content_param.AddItem(reward_cfg->reward_item.item_id, reward_cfg->reward_item.num, reward_cfg->reward_item.is_bind);
	}

	int length2 = SNPRINTF(mail_content_param.contenttxt, sizeof(mail_content_param.contenttxt), gamestring::g_cross_xiuluo_tower_reward_content,
		cgsxltur->max_layer + 1);
	if (length2 <= 0) return;

	if (length2 < (int)sizeof(mail_content_param.contenttxt))
	{
		length2 += SNPRINTF(((char *)mail_content_param.contenttxt) + length2, sizeof(mail_content_param.contenttxt) - length2, 
			gamestring::g_cross_xiuluo_tower_rank_reward_content, cgsxltur->rank_pos);
	}

	if (length2 > 0)
	{
		MailRoute::Instance().MailToUser(LongLongToUniqueUserID(cgsxltur->uuid).user_id, SYSTEM_MAIL_REASON_INVALID, mail_content_param);

		UNSTD_STATIC_CHECK(MAX_ATTACHMENT_ITEM_NUM == 3);
		gamelog::g_log_mail.printf(LL_INFO, "CrossXiuluota ActivityReward uid %d"
			"item1[ %s ], item2[ %s ], virtual_items[%s] ",
			UidToInt(user_id),
			ItemDataWrapperLog(&mail_content_param.item_list[0], 0), 
			ItemDataWrapperLog(&mail_content_param.item_list[1], 1), 
			MailVirtualItemLog(&mail_content_param.virtual_item_list));
	}
}

void SceneManager::OnKickCrossUser(const char *data, int length)
{
	crossgameprotocal::CrossGameKickUser *cgku = (crossgameprotocal::CrossGameKickUser *)data;

	Role *user = this->GetRole(IntToUid(cgku->bekick_uid));
	if (NULL != user && NULL != user->GetScene())
	{
		EngineAdapter::Instance().NetDisconnect(user->GetNetId(), user->GetUserId(), user->GetName(), user->GetScene()->GetSceneID(), "OnKickCrossUser");
	}
}

void SceneManager::OnCrossGetRoleInfoRequest(const char *data, int length)
{
	crossgameprotocal::CrossGameGetRoleInfoRequest *cgku = (crossgameprotocal::CrossGameGetRoleInfoRequest *)data;

	QueryHandler::Instance().OnQuery(cgku->target_uid, true, cgku->request_uid, cgku->request_plat_type);
}

void SceneManager::OnCrossHello(const char *data, int length)
{
	CrossManager::Instance().OnCrossHello();
}

void SceneManager::OnCrossSyncTitleInfo(const char *data, int length)
{
	crossgameprotocal::CrossGameSyncCrossPersonRankTitleInfo *cgscprti = (crossgameprotocal::CrossGameSyncCrossPersonRankTitleInfo *)data;

	CrossPersonRankShadow::Instance().OnSyncCrossTitleInfo(cgscprti);
}


void SceneManager::OnCrossGame1V1GotoScene(const char *data, int length)
{
	if (!CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	crossgameprotocal::CrossGame1V1GotoScene *cgs = (crossgameprotocal::CrossGame1V1GotoScene*)data;
	//UserID uid = LongLongToUniqueUserID(cgs->uuid).user_id;

	Role *role = this->GetRole(cgs->cross_uid);
	if (NULL == role)
	{
		return;
	}

	if (!IsCrossUser(cgs->cross_uid))
	{
		role->BackToOriginalServer();
		return;
	}

	if (!ActivityShadow::Instance().IsCrossActivityOpen(CROSS_ACTIVITY_TYPE_CROSS_1V1))
	{
		role->NoticeNum(errornum::EN_ENTER_ACTIVITY_NOT_START);
		ROLE_LOG_QUICK6(LOG_TYPE_CROSS_1V1, role, 1, 1, "ActivityNotStart", NULL); 

		role->BackToOriginalServer();
		return;
	}

	CrossActivity1v1FightUnit *match_unit = ActivityShadow::Instance().GetCross1v1FightMatchUnit(cgs->uuid);
	if (NULL == match_unit)
	{
		role->NoticeNum(errornum::EN_1V1_NOT_MATCH);
		ROLE_LOG_QUICK6(LOG_TYPE_CROSS_1V1, role, 1, 1, "CanNotGetMatchUnit", NULL); 

		role->BackToOriginalServer();
		return;
	}

	int activity_sceneid = Cross1V1CommonConfig::Instance().GetSceneID();
	Posi activity_pos;
	if (match_unit->uuid1 == cgs->uuid)
	{
		activity_pos = Cross1V1CommonConfig::Instance().GetPos1();
	}
	else
	{
		activity_pos = Cross1V1CommonConfig::Instance().GetPos2();
	}

	if (cgs->left_hp > 0)
	{
		Attribute init_hp = role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HP);
		int change_hp = cgs->left_hp - init_hp;
		role->ChangeHp(&change_hp, true);
	}
	else
	{
		role->Recover();
	}

	int add_max_hp_per = 0, add_gongji_per = 0;
	if (Cross1V1CommonConfig::Instance().GetDurLoseBuff(cgs->dur_lose_count, &add_max_hp_per, &add_gongji_per))
	{
		EffectBuff *effect_buff = new EffectBuff(INVALID_OBJ_ID, 1, 60000, 1, EffectBase::PRODUCT_METHOD_CROSS_1V1);
		effect_buff->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);

		int gongji_add_value = role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI) * add_gongji_per / 100;
		if (gongji_add_value < 0) gongji_add_value = 0;
		effect_buff->AddGongJiEffect(gongji_add_value, add_gongji_per);

		int hp_add_value = role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP) * add_max_hp_per / 100;
		if (hp_add_value < 0) hp_add_value = 0;
		effect_buff->AddAttrEffect(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP, hp_add_value, add_max_hp_per);

		role->AddEffect(effect_buff);
		role->ChangeHp(&hp_add_value, true);
	}

	World::GetInstWorld()->GetSceneManager()->GoTo(role, activity_sceneid, match_unit->fight_seq, activity_pos); 
}

void SceneManager::OnSyncCross1v1MatchInfo(const char *msg, int length)
{
	crossgameprotocal::CrossGameSyncCross1v1MatchInfo *cgscmi = (crossgameprotocal::CrossGameSyncCross1v1MatchInfo *)msg;
	ActivityShadow::Instance().OnCross1v1MatchInfo(cgscmi);

	int scene_id = this->GetSceneIDBySceneType(Scene::SCENE_TYPE_CROSS_1V1);
	if (scene_id > 0 && CrossConfig::Instance().IsHiddenServer())
	{
		FBConfigList::iterator i = m_fb_config_list.find(scene_id);
		if (i == m_fb_config_list.end()) return;

		for (int i = 0; i < cgscmi->unit_count && i < crossgameprotocal::CrossGameSyncCross1v1MatchInfo::MAX_FIGHT_UNIT_COUNT; ++i)
		{
			if (cgscmi->fight_unit_list[i].fight_seq > 0 && cgscmi->fight_unit_list[i].uuid1 > 0 && cgscmi->fight_unit_list[i].uuid2 > 0)
			{
				Scene *scene = NULL;
				this->CreateFB(scene_id, cgscmi->fight_unit_list[i].fight_seq, &scene, true, CROSS_ACTIVITY_1V1_BATTLE_TIME_S + 5);

				if (NULL != scene && Scene::SCENE_TYPE_CROSS_1V1 == scene->GetSceneType() && NULL != scene->GetSpecialLogic())
				{
					SpecialCross1v1 *special_cross_1v1 = (SpecialCross1v1*)(scene->GetSpecialLogic());
					special_cross_1v1->OnSetFighterInfo(cgscmi->fight_unit_list[i].uuid1, cgscmi->fight_unit_list[i].uuid2);
				}
			}
		}
	}
}

void SceneManager::OnCrossMultiuserChallengeStartMatch(const char *msg, int length)
{
	crossgameprotocal::CrossGameCrossMultiuserChallengeStartMatch *cgcmcsm = (crossgameprotocal::CrossGameCrossMultiuserChallengeStartMatch *)msg;
	if (0 == cgcmcsm->match_key) return;

	for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT * CROSS_MULTIUSER_CHALLENGE_SIDE_MAX; ++ i)
	{
		if (cgcmcsm->user_info_list[i].uuid <= 0) return;

		cgcmcsm->user_info_list[i].user_name[sizeof(GameName) - 1] = 0;
	}

	SpecialCrossMultiuserChallenge *special_cross_multiuser_challenge = this->GetSpecialCrossMultiuserChallenge(cgcmcsm->match_key, true);
	if (NULL != special_cross_multiuser_challenge)
	{
		special_cross_multiuser_challenge->OnMatchStart(cgcmcsm);
	}
}

void SceneManager::OnSyncCrossMultiuserChallengeMatchingState(const char *data, int length)
{
	crossgameprotocal::CrossGameMultiuserChallengeMatchingStateNotify *scmcms = (crossgameprotocal::CrossGameMultiuserChallengeMatchingStateNotify *)data;

	Role *role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(scmcms->cross_uid));
	if (NULL == role) return;
	role->GetRoleCross()->OnSyncCrossMultiuserChallengeMatchingState(scmcms);
}

void SceneManager::OnCrossGameMultiuserChallengeGotoScene(const char *data, int length)
{
	crossgameprotocal::CrossGameMultiuserChallengeGotoScene *gmcgs = (crossgameprotocal::CrossGameMultiuserChallengeGotoScene *)data;

	UserID user_id = IntToUid(gmcgs->cross_uid);
	if (!IsCrossUser(user_id)) 
	{
		return;
	}

	Role *role = World::GetInstWorld()->GetSceneManager()->GetRole(user_id);
	if (NULL == role) return;

	role->ClearFightBuffEffect(EffectBase::CLEAR_REASON_LEAVE_SCENE);

	int CROSS_MULTIUSER_CHALLENGE_SCENE_ID = CrossMultiUserChallengeConfig::Instance().GetMatchSceneID();

	Posi pos = CrossMultiUserChallengeConfig::Instance().GetRelivePos(gmcgs->side);
	World::GetInstWorld()->GetSceneManager()->GoTo(role, CROSS_MULTIUSER_CHALLENGE_SCENE_ID, gmcgs->fb_key, pos);
}

void SceneManager::OnCrossGlobalMultiuserChallengeScoreRankReward(const char *data, int length)
{
	crossgameprotocal::CrossGameMultiuserChallengeScoreRankReward *scmcms = (crossgameprotocal::CrossGameMultiuserChallengeScoreRankReward *)data;
	CrossRoute::Instance().OnCrossMultiuserChallengeScoreRankReward(scmcms);
}

void SceneManager::OnCrossGameUpdateCrossRecord(const char *msg, int length)
{
	crossgameprotocal::CrossGameUpdateCrossRecord *cgucr = (crossgameprotocal::CrossGameUpdateCrossRecord *)msg;
	if (cgucr->uid <= 0) return;

	CrossRecordManager::Instance().OnUpdateCrossRecord(IntToUid(cgucr->uid), cgucr);
}

void SceneManager::OncrossGameRankWeekRewardCommand(const char *msg, int length)
{
	if (CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	// 打一条日志展示协议信息
	crossgameprotocal::CrossGameRankWeekRewardCommand *cgrwrc = (crossgameprotocal::CrossGameRankWeekRewardCommand *)msg;

	for (int rank = 0; rank < cgrwrc->item_count; ++ rank)
	{
		crossgameprotocal::CrossGameRankWeekRewardCommand::Item &item = cgrwrc->item_list[rank];

		gamelog::g_log_cross.printf(LL_INFO, "OncrossGameRankWeekRewardCommand Protocal Detail: rank_type %d, rank %d, plat_type %d, uid %d, rank_value %lld",
			cgrwrc->rank_type, rank, item.plat_type, item.uid, item.rank_value);

		if (LocalConfig::Instance().GetPlatType() != item.plat_type)
		{
			gamelog::g_log_cross.printf(LL_INFO, "OncrossGameRankWeekRewardCommand not same plat: rank_type %d, rank %d, plat_type %d, uid %d, rank_value %lld",
				cgrwrc->rank_type, rank, item.plat_type, item.uid, item.rank_value);
		}
		else
		{
			UserCacheNode *user_node = UserCacheManager::Instance().GetUserNode(item.uid);
			if (NULL == user_node)
			{
				gamelog::g_log_cross.printf(LL_INFO, "OncrossGameRankWeekRewardCommand not exist this user: rank_type %d, rank %d, plat_type %d, uid %d, rank_value %lld",
					cgrwrc->rank_type, rank, item.plat_type, item.uid, item.rank_value);
			}
			else
			{
				bool send_reward_succ = false;
				std::string reward_str;

				const CrossRankWeekReward *reward_cfg = LOGIC_CONFIG->GetCrossRankWeekRewardCfg().GetReward(cgrwrc->rank_type, rank);
				if (NULL != reward_cfg)
				{
					// 发奖励
					static MailContentParam contentparam; contentparam.Reset();
					const ItemBase *reward_item_base = ITEMPOOL->GetItem(reward_cfg->reward_item.item_id);
					if (NULL != reward_item_base)
					{
						contentparam.item_list[0].item_id = reward_cfg->reward_item.item_id;
						contentparam.item_list[0].num = reward_cfg->reward_item.num;
						contentparam.item_list[0].is_bind = (reward_cfg->reward_item.is_bind) ? 1 : 0;
						contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime(); 
					}

					const char *tmp_str = ItemConfigDataLog(&reward_cfg->reward_item, NULL);
					reward_str = tmp_str;

					int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_cross_rank_week_reward_content, 
						cgrwrc->rank_type, rank + 1, (int)reward_cfg->reward_item.item_id);
					if (length > 0)
					{
						MailRoute::MailToUser(IntToUid(item.uid), SYSTEM_MAIL_REASON_INVALID, contentparam);
						send_reward_succ = true;
					}
				}

				PlatName plat_name;
				LocalConfig::GetPlatName(item.plat_type, plat_name);

				gamelog::g_log_cross.printf(LL_INFO, "OncrossGameRankWeekRewardCommand Reward : ret %d, rank_type %d, rank %d, plat_type %d, plat_name %s, "
					"uid %d, user_name %s, rank_value %lld, reward_item %s",
					(send_reward_succ ? 1 : 0), cgrwrc->rank_type, rank, item.plat_type, plat_name, user_node->uid, user_node->user_name,
					item.rank_value, reward_str.c_str());
			}
		}
	}
}


void SceneManager::OnCrossTuanzhanGotoScene(const char *data, int length)
{
	if (!CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	crossgameprotocal::CrossGameTuanzhanGotoScene *cgtzgs = (crossgameprotocal::CrossGameTuanzhanGotoScene *)data;

	UserID user_id = IntToUid(cgtzgs->cross_uid);
	if (!IsCrossUser(user_id))
	{
		return;
	}

	if (CROSS_ACTIVITY_TYPE_TUANZHAN != GetCrossUserCrossActivityType(user_id))
	{
		return;
	}

	Role *role = World::GetInstWorld()->GetSceneManager()->GetRole(user_id);
	if (NULL == role) return;

	const Posi enter_pos = CrossTuanzhanConfig::Instance().GetRandomRelivePos();
	int scene_id = CrossTuanzhanConfig::Instance().GetOtherCfg().scene_id;

	World::GetInstWorld()->GetSceneManager()->GoTo(role, scene_id, CROSS_TUANZHAN_SCENE_KEY, enter_pos);
}

void SceneManager::OnCrossBossCreateBossBroadcast(const char *data, int length)
{
	// 创建怪物传闻
	int msg_length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_cross_boss_refresh_boss_content);
	if (msg_length > 0) 
	{
		World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, msg_length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
	}
}

void SceneManager::OnCrossBossBossInfoReq(const char *data, int length)
{
	static Protocol::SCCrossBossBossInfoAck cbbia;
	cbbia.boss_count = 0;

	int scene_id_list[CROSS_BOSS_SCENE_MAX] = {0};
	int count = CrossBossConfig::Instance().GetSceneIdList(scene_id_list);
	for (int i = 0; i < count && i < CROSS_BOSS_SCENE_MAX; ++ i)
	{
		Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id_list[i], CROSS_PUBLIC_SCENE_KEY);
		if (NULL != scene && Scene::SCENE_TYPE_CROSS_BOSS == scene->GetSceneType() && NULL != scene->GetSpecialLogic())
		{
			SpecialCrossBoss *cross_boss = (SpecialCrossBoss *)scene->GetSpecialLogic();
			for (int k = 0; k < cross_boss->GetBossCount(); k++)
			{
				cbbia.boss_list[cbbia.boss_count].layer = i;
				cross_boss->GetCrossBossInfo(k, &cbbia.boss_list[cbbia.boss_count].boss_id, &cbbia.boss_list[cbbia.boss_count].next_flush_time);
				cbbia.boss_count++;
				if (cbbia.boss_count >= Protocol::SCCrossBossBossInfoAck::MAX_BOSS_COUNT) break;
			}
		}
	}

	crossgameprotocal::GameGameBossInfoReq *ggbir = (crossgameprotocal::GameGameBossInfoReq *)data;

	int send_length = sizeof(cbbia) - (Protocol::SCCrossBossBossInfoAck::MAX_BOSS_COUNT - cbbia.boss_count) * sizeof(cbbia.boss_list[0]);
	InternalComm::Instance().UserProtocalTransferToGame(ggbir->uuid, (const char *)&cbbia, send_length);
}

void SceneManager::OnSyncCrossTeamFBUserInfo(const char *data, int length)
{
	crossgameprotocal::SyncCrossTeamFBUserInfo *sctfbui = (crossgameprotocal::SyncCrossTeamFBUserInfo *)data;

	if (!CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	ActivityShadow::Instance().SyncCrossTeamFBRoomInfo(sctfbui->user_info);
}

void SceneManager::OnCrossActivityGotoScene(const char *data, int length)
{
	if (!CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	crossgameprotocal::CrossGameCrossActivityGotoScene *zgs = (crossgameprotocal::CrossGameCrossActivityGotoScene *)data;

	UserID user_id = IntToUid(zgs->cross_uid);
	if (!IsCrossUser(user_id)) 
	{
		return;
	}

	int act_type = GetCrossUserCrossActivityType(user_id);
	if (zgs->cross_activity_type != act_type)
	{
		return;
	}

	Role *role = World::GetInstWorld()->GetSceneManager()->GetRole(user_id);
	if (NULL == role) return;

	Posi enter_pos;
	int scene_id = 0;
	int target_scene_key = 0;

	switch (act_type)
	{
	case CROSS_ACTIVITY_TYPE_PASTURE:
		{
			enter_pos = CrossPastureConfig::Instance().GetOtherCfg().role_pos;
			scene_id = CrossPastureConfig::Instance().GetOtherCfg().scene_id;	
			target_scene_key = CROSS_PUBLIC_SCENE_KEY;
		}
		break;

	case CROSS_ACTIVITY_TYPE_CROSS_BOSS:
		{
			int scene_level = role->GetRoleCross()->GetCrossBossSceneLevel();
			const CrossBossSceneCfg *boss_cfg = CrossBossConfig::Instance().GetCrossBossSceneCfg(scene_level);
			if (NULL == boss_cfg)
			{
				return;
			}

			enter_pos = boss_cfg->enter_pos;
			scene_id = boss_cfg->scene_id;
			target_scene_key = CROSS_PUBLIC_SCENE_KEY;
		}
		break;

	case CROSS_ACTIVITY_TYPE_TEAM_FB:
		{
			const CrossTeamFBUserInfo *user_info = ActivityShadow::Instance().GetCrossTeamFBUserInfo(UniqueUserIDToLongLong(role->GetRoleCross()->GetCrossOriginalUniqueUserID()));
			if (NULL == user_info) return;

			const CrossTeamFBLayerCfg *cfg = LOGIC_CONFIG->GetCrossTeamFBConfig().GetCrossTeamFBLayerCfg(user_info->layer);
			if (NULL == cfg) return;

			enter_pos = cfg->enter_pos;
			scene_id = cfg->scene_id;
			target_scene_key = user_info->room + 1;
		}
		break;

	case CROSS_ACTIVITY_TYPE_HOT_SPRING:
		{
			enter_pos = CrossHotSpringConfig::Instance().GetEnterPos();
			scene_id = CrossHotSpringConfig::Instance().GetSceneID();
			target_scene_key = CROSS_HS_SCENE_KEY;
		}
		break;

	case CROSS_ACTIVITY_TYPE_SHUIJING:
		{
			enter_pos = CrossShuiJingConfig::Instance().GetOtherCfg().realive_pos;
			scene_id = CrossShuiJingConfig::Instance().GetOtherCfg().scene_id;	
			target_scene_key = CROSS_PUBLIC_SCENE_KEY;
		}
		break;

	case CROSS_ACTIVITY_TYPE_CROSS_GUILDBATTLE:
	{
		scene_id = role->GetRoleCross()->GetCrossGuildBattleSceneId();
		enter_pos = CrossGuildBattleConfig::Instance().GetRandEnterPosBySceneID(scene_id);
		if (enter_pos == Posi(0, 0))
		{
			return;
		}

		target_scene_key = CROSS_PUBLIC_SCENE_KEY;
	}
	break;

	case CROSS_ACTIVITY_TYPE_TIANJIANG_BOSS:
	{
		const int select_boss_id = role->GetRoleCross()->GetCrossTianjiangBossSelectBossID();
		const CrossTianjiangMonsterConfig *monster_cfg = CrossTianjiangBossConfig::Instance().GetMonsterCfg(select_boss_id);
		if (NULL == monster_cfg)
		{
			role->BackToOriginalServer();
			return;
		}

		scene_id = monster_cfg->scene_id;
		enter_pos = monster_cfg->pos;

		const int DELTA_POS_LEN = 5;
		enter_pos.x += RandomNum(DELTA_POS_LEN * 2) - DELTA_POS_LEN;
		enter_pos.y += RandomNum(DELTA_POS_LEN * 2) - DELTA_POS_LEN;

		target_scene_key = CROSS_PUBLIC_SCENE_KEY;
	}
	break;

	case CROSS_ACTIVITY_TYPE_SHENWU_BOSS:
	{
		const int select_boss_id = role->GetRoleCross()->GetCrossShenwuBossSelectBossID();
		const CrossShenwuMonsterConfig *monster_cfg = CrossShenwuBossConfig::Instance().GetMonsterCfg(select_boss_id);
		if (NULL == monster_cfg)
		{
			role->BackToOriginalServer();
			return;
		}

		scene_id = monster_cfg->scene_id;
		enter_pos = monster_cfg->pos;

		const int DELTA_POS_LEN = 5;
		enter_pos.x += RandomNum(DELTA_POS_LEN * 2) - DELTA_POS_LEN;
		enter_pos.y += RandomNum(DELTA_POS_LEN * 2) - DELTA_POS_LEN;

		target_scene_key = CROSS_PUBLIC_SCENE_KEY;
	}
	break;

	case CROSS_ACTIVITY_TYPE_COMMON_BOSS:
	{
		static Protocol::CSEnterBossFamily ebf;

		if (!role->GetRoleCross()->GetCrossCommonBossEnterInfo(&ebf))
		{
			role->BackToOriginalServer();
			return;
		}

		Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(ebf.scene_id, 0);
		if (NULL == scene)
		{
			role->BackToOriginalServer();
			return;
		}

		scene_id = ebf.scene_id;
		target_scene_key = 0;

		switch (ebf.enter_type)
		{
		case Protocol::BOSS_ENTER_TYPE_BOSS_FAMILY:
			{
				const BossFamilyBossInfoCfg *boss_info_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyBossInfo(ebf.boss_id);
				if (nullptr == boss_info_cfg || 0 == boss_info_cfg->is_cross_boss)
				{
					role->BackToOriginalServer();
					return;
				}

				enter_pos = boss_info_cfg->born_pos;
			}
			break;
		}
	}
	break;

	case CROSS_ACTIVITY_TYPE_MINING:
	{
		enter_pos = CrossMiningConfig::Instance().GetOtherCfg().realive_pos;
		scene_id = CrossMiningConfig::Instance().GetOtherCfg().scene_id;
		target_scene_key = CROSS_PUBLIC_SCENE_KEY;
	}
	break;

	case CROSS_ACTIVITY_TYPE_FISHING:
	{
		const CrossFishingOtherConfig& other_cfg = CrossFishingConfig::Instance().GetOtherCfg();
		scene_id = other_cfg.sceneid;
		enter_pos = other_cfg.enter_pos;
		target_scene_key = CROSS_PUBLIC_SCENE_KEY;
	}
	break;

	default:
		return;
	}

	World::GetInstWorld()->GetSceneManager()->GoTo(role, scene_id, target_scene_key, enter_pos);
}

void SceneManager::OnCrossGameSendMailToUser(const char *msg, int length)
{
	crossgameprotocal::CrossGameSendMailToUser *cgsmtu = (crossgameprotocal::CrossGameSendMailToUser *)msg;

	static MailContentParam contentparam; contentparam.Reset();
	contentparam = cgsmtu->contentparam;

	MailRoute::MailToUser(IntToUid(cgsmtu->user_id), SYSTEM_MAIL_REASON_INVALID, contentparam);
}

void SceneManager::OnCrossGameSingleChat(const char *msg, int length)
{
	crossgameprotocal::CrossGameSingleChat *cgsc = (crossgameprotocal::CrossGameSingleChat *)msg;

	ChatManager::Instance().OnCrossSingleChat(cgsc->to_uid, (const char *)cgsc + sizeof(crossgameprotocal::CrossGameSingleChat), length - sizeof(crossgameprotocal::CrossGameSingleChat));
}

void SceneManager::OnCrossGuildBattleGetBossInfoResp(const char *data, int length)
{
	if (!CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	crossgameprotocal::CrossGameGetGuildBattleBossInfoReq *resp_msg = (crossgameprotocal::CrossGameGetGuildBattleBossInfoReq *)data;
	Scene *scene = this->GetSceneById(resp_msg->scene_id, CROSS_PUBLIC_SCENE_KEY);
	if (NULL != scene)
	{
		SpecialCrossGuildBattle *scene_logical = (SpecialCrossGuildBattle *)scene->GetSpecialLogic();
		scene_logical->SynBossInfoToOrigin(resp_msg->uuid);
	}
}

void SceneManager::OnCrossGuildBattleGetMonsterInfoResp(const char *data, int length)
{
	if (!CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	crossgameprotocal::CrossGameGetGuildBattleMonsterInfoReq *resq_msg = (crossgameprotocal::CrossGameGetGuildBattleMonsterInfoReq *)data;
	int scene_id_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM] = { 0 };
	CrossGuildBattleConfig::Instance().GetGuildBattleSceneIdList(scene_id_list);

	static Protocol::SCCrossGuildBattleGetMonsterInfoResp pro;
	memset(pro.scene_list, 0, sizeof(pro.scene_list));

	for (int i = 0; i < CROSS_GUILDBATTLE_MAX_SCENE_NUM; ++i)
	{
		Scene *scene = this->GetSceneById(scene_id_list[i], CROSS_PUBLIC_SCENE_KEY);
		if (nullptr != scene && Scene::SCENE_TYPE_CROSS_GUILDBATTLE == scene->GetSceneType())
		{
			SpecialCrossGuildBattle *special = (SpecialCrossGuildBattle *)scene->GetSpecialLogic();
			if (nullptr != special)
			{
				pro.scene_list[i] = special->GetSpecialMonsterCount();
			}
		}
	}

	InternalComm::Instance().UserProtocalTransferToGame(resq_msg->uuid, (const char *)&pro, sizeof(pro));
}

void SceneManager::OnCrossGuildBattleSpecialTimeNotice(const char *data, int length)
{
	ActivityShadow::Instance().OnCrossGuildBattleSpecialTimeNotice();
}

void SceneManager::OnCrossGameSyncCrossRandActivityData(const char *msg, int length)
{
	crossgameprotocal::CrossGameSyncCrossRandActivityData *srad = (crossgameprotocal::CrossGameSyncCrossRandActivityData *)msg;
	CrossRAManagerLocal::Instance().OnSyncActivityData(srad, length);
}

void SceneManager::OnHiddenSyncToGame(const char *msg, int length)
{
	crossgameprotocal::HiddenServerSyncToCommonServer *hstg = (crossgameprotocal::HiddenServerSyncToCommonServer *)msg;

	if (hstg->is_to_all)
	{
		World::GetInstWorld()->SendToAllGateway(msg + sizeof(crossgameprotocal::HiddenServerSyncToCommonServer), length);
	}
	else
	{
		this->SendToUser(LongLongToUniqueUserID(hstg->uuid).user_id, msg + sizeof(crossgameprotocal::HiddenServerSyncToCommonServer), length);
	}
}

void SceneManager::OnSyncCrossTianjiangBossInfo(const char *msg, int length)
{
	crossgameprotocal::CrossGameCrossTianjiangBossStatus *ctjbs = (crossgameprotocal::CrossGameCrossTianjiangBossStatus *)msg;
	
	for (int i = 0; i < ctjbs->boss_count && i < CROSS_TJ_SW_BOSS_SCENE_MONSTER_COUNT_MAX; ++i)
	{
		ActivityShadow::Instance().OnSyncCrossTianjiangBossInfo(&ctjbs->boss_info_list[i]);
	}

	ActivityShadow::Instance().OnGetCrossTianjiangBossInfo();
}

void SceneManager::OnGetCrossTianjiangBossStatusInfo(const char *msg, int length)
{
	if (!CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	crossgameprotocal::CrossGameSyncTianjiangBossStatusReq *stbsr = (crossgameprotocal::CrossGameSyncTianjiangBossStatusReq *)msg;

	int scene_id_list[CROSS_TIANJIANG_BOSS_MAX_LAYER] = { 0 };
	int count = CrossTianjiangBossConfig::Instance().GetSceneIdList(scene_id_list);

	for (int i = 0; i < count && i < CROSS_BOSS_SCENE_MAX; ++i)
	{
		SpecialCrossTianjiangBoss *special_tianjiang_boss = World::GetInstWorld()->GetSceneManager()->GetSpecialCrossTianjiangBoss(scene_id_list[i], CROSS_PUBLIC_SCENE_KEY);
		if (nullptr != special_tianjiang_boss)
		{
			special_tianjiang_boss->SyncMonsterInfo(stbsr->global_netid);
		}
	}
}

void SceneManager::OnSyncCrossShenwuBossInfo(const char *msg, int length)
{
	crossgameprotocal::CrossGameCrossShenwuBossStatus *ctjbs = (crossgameprotocal::CrossGameCrossShenwuBossStatus *)msg;

	for (int i = 0; i < ctjbs->boss_count && i < CROSS_TJ_SW_BOSS_SCENE_MONSTER_COUNT_MAX; ++i)
	{
		ActivityShadow::Instance().OnSyncCrossShenwuBossInfo(&ctjbs->boss_info_list[i]);
	}

	ActivityShadow::Instance().OnGetCrossShenwuBossInfo();
}

void SceneManager::OnGetCrossShenwuBossStatusInfo(const char *msg, int length)
{
	if (!CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	crossgameprotocal::CrossGameSyncShenwuBossStatusReq *sysbsr = (crossgameprotocal::CrossGameSyncShenwuBossStatusReq *)msg;

	int scene_id_list[CROSS_SHENWU_BOSS_MAX_LAYER] = { 0 };
	int count = CrossShenwuBossConfig::Instance().GetSceneIdList(scene_id_list);

	for (int i = 0; i < count && i < CROSS_BOSS_SCENE_MAX; ++i)
	{
		SpecialCrossShenwuBoss *special_shenwu_boss = World::GetInstWorld()->GetSceneManager()->GetSpecialCrossShenwuBoss(scene_id_list[i], CROSS_PUBLIC_SCENE_KEY);
		if (nullptr != special_shenwu_boss)
		{
			special_shenwu_boss->SyncMonsterInfo(sysbsr->global_netid);
		}
	}
}

void SceneManager::OnCrossFishingInfoSync(const char *data, int length)
{
	crossgameprotocal::CrossGameFishingInfoSync *cgfis = (crossgameprotocal::CrossGameFishingInfoSync *)data;

	if (cgfis->rank <= CROSS_FISHING_TOP_RANK_COUNT_MAX)
	{
		//策划需要玩家的称号带上去且提示战力提升，5s玩家从跨服回到本服
		//CrossFishingCalcTopTimerCallback *timer = new CrossFishingCalcTopTimerCallback(cgfis->rank, cgfis->uid);
		//EngineAdapter::Instance().CreateTimer(5000, timer);

		WorldStatus::Instance().SetCrossFishingTopRankUid(cgfis->rank, cgfis->uid);
	}
}

void SceneManager::OnCrossShenwuBossCanEnterNotice(const char *msg, int length)
{
	ActivityShadow::Instance().OnCrossShenwuBossCanEnterNotice();
}

void SceneManager::OnCrossCommonBossInfoChange(const char *msg, int length)
{
	crossgameprotocal::CrossGameCrossCommonBossInfoChange *sccbi = (crossgameprotocal::CrossGameCrossCommonBossInfoChange *)msg;

	BossFamilyManager::Instance().OnCrossCommonBossInfoChange(sccbi);
}

void SceneManager::OnSyncCrossCommonBossInfoReq(const char *msg, int length)
{
	crossgameprotocal::CrossGameSyncCrossCommonBossInfoReq *sccbir = (crossgameprotocal::CrossGameSyncCrossCommonBossInfoReq *)msg;
	BossFamilyManager::Instance().OnCrossCommonBossInfoSyncReq(sccbir->global_netid);
}

void SceneManager::OnSyncCrossCommonBossInfo(const char *msg, int length)
{
	crossgameprotocal::CrossGameSyncCrossCommonBossInfo *sccbi = (crossgameprotocal::CrossGameSyncCrossCommonBossInfo *)msg;
	BossFamilyManager::Instance().OnSyncCrossCommonBossInfo(sccbi);
}


//todo huangjibin
//class CrossMiningCalcTopTimerCallback : public ITimerCallback
//{
//public:
//	CrossMiningCalcTopTimerCallback(int rank, int uid);
//	virtual ~CrossMiningCalcTopTimerCallback();
//
//	virtual void OnTimer()
//	{
//		WorldStatus::Instance().SetCrossMiningTopRankUid(m_rank, m_uid);
//	}
//
//	virtual void Free() { delete this; }
//
//private:
//
//	int m_rank;
//	int m_uid;
//};

void SceneManager::OnCrossMiningInfoSync(const char *data, int length)
{
	crossgameprotocal::CrossGameMiningInfoSync *miistg = (crossgameprotocal::CrossGameMiningInfoSync *)data;

	//同步跨服挖矿前三玩家
	if (miistg->rank <= CROSS_MINING_TOP_RANK_COUNT_MAX)
	{
		//策划需要玩家的称号带上去且提示战力提升，延迟5s再设置排名

		//CrossMiningCalcTopTimerCallback *timer = new CrossMiningCalcTopTimerCallback(miistg->rank, miistg->uid);
		//EngineAdapter::Instance().CreateTimer(5000, timer);
		WorldStatus::Instance().SetCrossMiningTopRankUid(miistg->rank, miistg->uid);
	}

	// 积分邮件
	//if (cross_mining_score > 0)
	//{
	//	static MailContentParam content_param; content_param.Reset();

	//	content_param.AddVirtualItem(MAIL_VIRTUAL_ITEM_CONVERTSHOP_DAILYSCORE, cross_mining_score);

	//	int mail_content_length = SNPRINTF(content_param.contenttxt, sizeof(content_param.contenttxt), gamestring::g_cross_mining_score_reward_mail_content,
	//		CROSS_ACTIVITY_TYPE_MINING, cross_mining_score);
	//	if (mail_content_length > 0)
	//	{
	//		UserMailManager::Instance().MailToUser(MAIL_TYPE_SYSTEM, IntToUid(miistg->uid), SYSTEM_MAIL_REASON_INVALID, content_param);
	//	}
	//}
}

void SceneManager::OnCrossSyncWorldStutsInfo(const char *data, int length)
{
	crossgameprotocal::CrossGameWorldStatusInfo *cgwsi = (crossgameprotocal::CrossGameWorldStatusInfo *)data;
	
	WorldStatus::Instance().OnCrossSyncWorldStatusInfo(cgwsi);
}

void SceneManager::OnCrossForbidRoleTalk(const char *data, int length)
{
	crossgameprotocal::CrossGameForbidTalk *cgft = (crossgameprotocal::CrossGameForbidTalk *)data;

	Role *role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(cgft->cross_role_id));
	if (nullptr != role)
	{
		role->ForbidTalk(cgft->forbid_time, __FUNCTION__, __FUNCTION__);
	}
}