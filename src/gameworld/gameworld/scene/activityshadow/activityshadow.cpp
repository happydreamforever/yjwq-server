#include "activityshadow.hpp"
#include "math.h"
#include "world.h"
#include "scene/speciallogic/worldspecial/specialzhuxie.hpp"
#include "scene/speciallogic/worldspecial/specialshuijing.hpp"
#include "scene/speciallogic/worldspecial/specialqunxianluandou.hpp"
#include "scene/speciallogic/worldspecial/specialgongchengzhan.hpp"
#include "scene/speciallogic/worldspecial/specialxianmengzhan.hpp"
#include "scene/speciallogic/worldspecial/specialnationalboss.hpp"
#include "scene/speciallogic/worldspecial/specialyizhandaodi.hpp"
#include "scene/speciallogic/worldspecial/specialwuxingguaji.hpp"
#include "scene/speciallogic/worldspecial/specialcrossxiuluotower.hpp"
#include "scene/speciallogic/worldspecial/specialguildbattlenew.hpp"
#include "scene/speciallogic/worldspecial/specialmillionaire.hpp"
#include "scene/speciallogic/worldspecial/specialxingzuoyiji.hpp"
#include "scene/speciallogic/worldspecial/specialcrossguildbattle.hpp"
#include "config/logicconfigmanager.hpp"
#include "config/activityconfig/randactivityconfig.hpp"
#include "config/activityconfig/zhuxieconfig.hpp"
#include "servercommon/string/gameworldstr.h"
#include "other/route/mailroute.hpp"
#include "other/event/eventhandler.hpp"
#include "obj/character/role.h"
#include "obj/character/monster.h"
#include "obj/otherobj/gatherobj.h"
#include "item/itempool.h"
#include "monster/monsterpool.h"
#include "internalcomm.h"
#include "gamelog.h"
#include "config/sharedconfig/sharedconfig.h"
#include "gameworld/globalconfig/globalconfig.h"
#include "scene/worldshadow/worldshadow.hpp"
#include "global/activity/activitymanager.hpp"
#include "global/rank/rankmanager.hpp"
#include "servercommon/serverconfig/crossxiuluotowercommonconfig.hpp"
#include "global/cross/crossactivity/crossrecordmanager.hpp"
#include "servercommon/serverconfig/crossconfig.hpp"
#include "servercommon/serverconfig/cross1v1commonconfig.hpp"
#include "servercommon/serverconfig/crosshotspringconfig.hpp"
#include "servercommon/serverconfig/crosstuanzhanconfig.hpp"
#include "servercommon/serverconfig/crosspastureconfig.hpp"
#include "scene/speciallogic/worldspecial/huangchenghuizhanmgr.hpp"
#include "scene/speciallogic/worldspecial/campdefendmanager.hpp"
#include "scene/speciallogic/worldspecial/specialcrosstuanzhan.hpp"
#include "scene/speciallogic/worldspecial/specialcrosspasture.hpp"
#include "servercommon/serverconfig/crossbossconfig.hpp"
#include "scene/speciallogic/worldspecial/specialcrossboss.hpp"
#include "scene/speciallogic/worldspecial/specialcrosshotspring.hpp"
#include "scene/speciallogic/worldspecial/specialtianjiangcaibao.h"
#include "scene/speciallogic/worldspecial/specialwanglingexplore.h"
#include "scene/speciallogic/worldspecial/specialterritorywar.hpp"
#include "scene/speciallogic/worldspecial/specialcrossshuijing.hpp"
#include "servercommon/serverconfig/crossshuijingconfig.hpp"
#include "servercommon/serverconfig/crosstianjiangbossconfig.hpp"
#include "servercommon/serverconfig/crossshenwubossconfig.hpp"
#include "global/randactivity/randactivitymanager.hpp"
#include "global/guild/guildmanager.hpp"
#include "global/guild/guild.hpp"
#include "global/usercache/usercache.hpp"
#include "config/activityconfig/millionaireconfig.hpp"
#include "config/activityconfig/territorywarconfig.hpp"
#include "other/shenzhouweapon/shenzhouweaponconfig.hpp"
#include "other/shenzhouweapon/shenzhouweapon.hpp"
#include "config/activityconfig/moshenjianglinconfig.hpp"
#include "config/activityconfig/guajiactivityconfig.hpp"
#include "config/activityconfig/qunxianluandouconfig.hpp"
#include "item/knapsack.h"
#include "other/cross/rolecross.h"
#include "servercommon/serverconfig/crossguildbattleconfig.hpp"
#include "other/shenshou/shenshou.hpp"
#include "global/worldstatus/worldstatus.hpp"
#include "servercommon/crossrandactivitydef.hpp"
#include "config/guajisceneconfig.hpp"
#include "scene/speciallogic/worldspecial/specialcrossfishing.hpp"
#include "servercommon/serverconfig/crossminingconfig.hpp"
#include "scene/speciallogic/worldspecial/specialcrossmining.hpp"
#include "other/weekendboss/weekendbossconfig.hpp"
#include "other/tianshenhuti/tianshenhuti.hpp"
#include <algorithm>
#include "protocal/msgfb.h"

ActivityShadow::ActivityShadow() 
	: m_next_monster_invade_time(0), m_next_millionaire_refresh_box_time(0), m_next_millionaire_refresh_boss_time(0), m_guaji_reward_next_timetamp(0), m_cross_xiuluo_tower_rank_count(0), 
	m_cross_xiuluo_tower_max_layer(0), m_cross_1v1_fight_start_time(0), m_cross_1v1_last_match_time(0), m_cross_1v1_next_match_time(0), m_shenzhou_weapon_gather_num(0),
	m_shenzhou_weapon_next_refresh_gather_time(0), m_xiuluotower_boss_refresh_time(0), m_xiuluotower_boss_count(0), m_xiuluotower_server_daily_drop_title_num_limit(0), 
	m_xiuluotower_server_daily_drop_mount_num_limit(0), m_xiuluotower_server_daily_gold_box_num_limit(0), m_xiuluotower_server_daily_drop_title_num(0), 
	m_xiuluotower_server_daily_drop_mount_num(0), m_xiuluotower_server_daily_gold_box_num(0), m_guild_battle_daily_drop_wing_num(0), m_weekend_score_next_rank_time(0)
{
	memset(m_csa_sub_activity_state_list, 0, sizeof(m_csa_sub_activity_state_list)); 
}

ActivityShadow::~ActivityShadow()
{

}

ActivityShadow & ActivityShadow::Instance()
{
	static ActivityShadow shadow;
	return shadow;
}

bool ActivityShadow::SetActivityStatus(ActivityStatus *as)
{
	int activity_type = as->activity_type;
	if (ACTIVITY_TYPE_INVALID < activity_type && activity_type < ACTIVITY_TYPE_MAX)
	{
		m_activity_status[activity_type].status = as->status;
		if (as->activity_begin_time > 0) m_activity_status[activity_type].activity_begin_time = as->activity_begin_time;
		if (as->activity_end_time > 0) m_activity_status[activity_type].activity_end_time = as->activity_end_time;
	}
	else if (SPECIAL_ACTIVITY_TYPE_INVALID < activity_type && activity_type < SPECIAL_ACTIVITY_TYPE_RESVERED)
	{
		int special_activity_type = activity_type - SPECIAL_ACTIVITY_TYPE_INVALID;
		if (0 < special_activity_type && special_activity_type < SPECIAL_ACTIVITY_TYPE_MAX)
		{
			m_special_activity_status[special_activity_type].status = as->status;
			m_special_activity_status[special_activity_type].activity_begin_time = as->activity_begin_time;
			m_special_activity_status[special_activity_type].activity_end_time = as->activity_end_time;
		}
	}
	else if (RAND_ACTIVITY_TYPE_BEGIN <= activity_type && activity_type < RAND_ACTIVITY_TYPE_END)
	{
		int rand_activity_type = activity_type - RAND_ACTIVITY_TYPE_BEGIN;
		if (0 <= rand_activity_type && rand_activity_type < RAND_ACTIVITY_TYPE_MAX)
		{
			m_rand_activity_status[rand_activity_type].status = as->status;
			m_rand_activity_status[rand_activity_type].activity_begin_time = as->activity_begin_time;
			m_rand_activity_status[rand_activity_type].activity_end_time = as->activity_end_time;
		}
	}

	else if (CROSS_RAND_ACTIVITY_TYPE_BEGIN <= activity_type && activity_type < CROSS_RAND_ACTIVITY_TYPE_END)
	{
		int cross_rand_activity_index = activity_type - CROSS_RAND_ACTIVITY_TYPE_BEGIN;
		if (0 <= cross_rand_activity_index && cross_rand_activity_index < CROSS_RAND_ACTIVITY_TYPE_MAX_COUNT)
		{
			m_cross_rand_activity_status[cross_rand_activity_index].status = as->status;
			m_cross_rand_activity_status[cross_rand_activity_index].activity_begin_time = as->activity_begin_time;
			m_cross_rand_activity_status[cross_rand_activity_index].activity_end_time = as->activity_end_time;
		}
	}
	else
	{
		return false;
	}

	return true;
}

void ActivityShadow::OnSyncActivityStatus(ActivityStatus *as)
{
	if (!this->SetActivityStatus(as)) return;

	UNSTD_STATIC_CHECK(35 == ACTIVITY_TYPE_MAX);

	switch (as->activity_type)
	{
	case ACTIVITY_TYPE_ZHUXIE:
		{
			if (ACTIVITY_STATUS_CLOSE == as->status)
			{
				this->OnZhuxieClose();
			}

			m_zhuxie_usermap.clear(); 

			for (int i = 0; i < ACTIVITY_ROOM_MAX; i++)
			{
				SpecialZhuXie *zhuxie_logic = World::GetInstWorld()->GetSceneManager()->GetSpecialZhuXie(this->GetFBKeyByRoomIndex(i), true);
				if (NULL != zhuxie_logic)
				{
					zhuxie_logic->OnActivityStatusChange(as->status);
				}
			}
		}
		break;

	case ACTIVITY_TYPE_MONSTER_INVADE:
		{
			if (ACTIVITY_STATUS_OPEN == as->status)
			{
				m_next_monster_invade_time = EngineAdapter::Instance().Time();
			}
			else if (ACTIVITY_STATUS_CLOSE == as->status)
			{
				m_next_monster_invade_time = 0;
			}
		}
		break;

	case ACTIVITY_TYPE_NATIONAL_BOSS:
		{
			SpecialNationalBoss *nb_logic = World::GetInstWorld()->GetSceneManager()->GetSpecialNationBoss(this->GetFBKeyByRoomIndex(0), true);
			if (NULL != nb_logic)
			{
				nb_logic->OnActivityStatusChange(as->status);
			}
		}
		break;

	case ACTIVITY_TYPE_QUNXIANLUANDOU:
		{
			for (int i = 0; i < ACTIVITY_ROOM_MAX; i++)
			{
				SpecialQunXianLuanDou *qunxianluandou_logic = World::GetInstWorld()->GetSceneManager()->GetSpecialQunXianLuanDou(this->GetFBKeyByRoomIndex(i), true);
				if (NULL != qunxianluandou_logic)
				{
					qunxianluandou_logic->OnActivityStatusChange(as->status);
				}
			}

			if(ACTIVITY_STATUS_CLOSE == as->status)
			{
				if (0 == WorldStatus::Instance().GetOpenServerQunxianID() && RandActivityManager::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OPEN_SERVER_BATTLE))
				{
					UserID first_use_id = INVALID_USER_ID;
					RankManager::Instance().GetPersonRank()->GetRankTopUser(PERSON_RANK_TYPE_QUNXIANLUANDOU, 1, &first_use_id);
					if (INVALID_USER_ID != first_use_id)
					{
						UserCacheNode *user_node = UserCacheManager::Instance().GetUserNode(UidToInt(first_use_id));
						if (NULL != user_node)
						{
							WorldStatus::Instance().SetOpenServerQunxianID(UidToInt(first_use_id));
							MailContentParam contentparam; contentparam.Reset();

							ItemConfigData reward_list[MAX_ATTACHMENT_ITEM_NUM];
							int reward_count = LOGIC_CONFIG->GetQunXianLuanDouConfig().GetOpenServerReward(reward_list);
							for (int item_count = 0; item_count < reward_count && item_count < MAX_ATTACHMENT_ITEM_NUM; item_count++)
							{
								if (reward_list[item_count].num > 0)
								{
									contentparam.AddItem(reward_list[item_count].item_id, reward_list[item_count].num, reward_list[item_count].is_bind);
									LOG_QUICK12(gamelog::g_log_quick, LOG_TYPE_ACTIVITY_QUNXIANLUANDOU, user_node->uid, user_node->user_name, NULL, user_node->level, reward_list[item_count].item_id, "Reward", NULL, reward_list[item_count].num, reward_list[item_count].is_bind, 0, 0);
								}
							}

							int length_1 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_qunxianluandou_qunxian_open_server);

							if (length_1 > 0)
							{
								MailRoute::MailToUser(IntToUid(user_node->uid), SYSTEM_MAIL_REASON_INVALID, contentparam);
							}
						}
					}
				}
			}
		}
		break;
	
	case ACTIVITY_TYPE_GONGCHENGZHAN:
		{
			SpecialGongChengZhan *gongchengzhan_logic = World::GetInstWorld()->GetSceneManager()->GetSpecialGongChengZhan(this->GetFBKeyByRoomIndex(0), true);	// 只创建一个副本
			if (NULL != gongchengzhan_logic)
			{
				gongchengzhan_logic->OnActivityStatusChange(as->status);
			}
		}
		break;

	case ACTIVITY_TYPE_XIANMENGZHAN:
		{
			SpecialXianMengZhan *xianmengzhan_logic = World::GetInstWorld()->GetSceneManager()->GetSpecialXianMengZhan(this->GetFBKeyByRoomIndex(0), true);
			if (NULL != xianmengzhan_logic)
			{
				xianmengzhan_logic->OnActivityStatusChange(as->status);
			}
		}
		break;

	case ACTIVITY_TYPE_YIZHANDAODI:
		{
			for (int i = 0; i < ACTIVITY_ROOM_MAX; i++)
			{
				SpecialYiZhanDaoDi *yizhandaodi_logic = World::GetInstWorld()->GetSceneManager()->GetSpecialYiZhanDaoDi(this->GetFBKeyByRoomIndex(i), true);
				if (NULL != yizhandaodi_logic)
				{
					yizhandaodi_logic->OnActivityStatusChange(as->status);
				}
			}
		}
		break;
	
	case ACTIVITY_TYPE_WEEKEND_BOSS:
		{
			if (ACTIVITY_STATUS_OPEN == as->status)	
			{
				this->OnWeekendBossOpen();
			}
			else if (ACTIVITY_STATUS_CLOSE == as->status)
			{
				this->OnWeekendBossClose();
			}
		}
		break;

	case ACTIVITY_TYPE_GUAJI:
		{
			if (ACTIVITY_STATUS_OPEN == as->status)	
			{
				this->OnGuaJiActivityOpen();
			}
			else if (ACTIVITY_STATUS_CLOSE == as->status)
			{
				this->OnGuaJiActivityClose();
			}
		}
		break;

	case ACTIVITY_TYPE_WUXING_GUAJI:
		{
			for (int i = 0; i < ACTIVITY_ROOM_MAX; i++)
			{
				SpecialWuXingGuaJi *wuxingguaji_logic = World::GetInstWorld()->GetSceneManager()->GetSpecialWuXingGuaJi(this->GetFBKeyByRoomIndex(i), true);
				if (NULL != wuxingguaji_logic)
				{
					wuxingguaji_logic->OnActivityStatusChange(as->status);
				}
			}
		}
		break;

	case ACTIVITY_TYPE_SHUIJING:
		{
			SpecialShuiJing *shuijing_logic = World::GetInstWorld()->GetSceneManager()->GetSpecialShuiJing(this->GetFBKeyByRoomIndex(0), true);
			if (NULL != shuijing_logic)
			{
				shuijing_logic->OnActivityStatusChange(as->status);
			}
		}
		break;

	case ACTIVITY_TYPE_HUANGCHENGHUIZHAN:
		{
			HuangchenghuizhanMgr::Instance().OnActivityStatusChange(as->status);
		}
		break;

	case ACTIVITY_TYPE_CAMP_DEFEND1:
	case ACTIVITY_TYPE_CAMP_DEFEND2:
	case ACTIVITY_TYPE_CAMP_DEFEND3:
		{
			CampDefendMgr::Instance().OnActivityStatusChange(as->status, as->activity_type);
		}
		break;

	case ACTIVITY_TYPE_GUILDBATTLE:
		{
			SpecialGuildBattleNew * guildbattle_logic = World::GetInstWorld()->GetSceneManager()->GetSpecialGuildBattle(this->GetFBKeyByRoomIndex(0), true);	
			if (NULL != guildbattle_logic)
			{
				guildbattle_logic->OnActivityStatusChange(as->status);
			}
		}
		break;

	case ACTIVITY_TYPE_TIANJIANGCAIBAO:
		{
			SpecialTianJiangCaiBao *tjcb_logic = World::GetInstWorld()->GetSceneManager()->GetSpecialTianJiangCaiBao(this->GetFBKeyByRoomIndex(0), true);
			if (NULL != tjcb_logic)
			{
				tjcb_logic->OnActivityStatusChange(as->status);
			}
		}
		break;

	case ACTIVITY_TYPE_MILLIONAIRE:
		{
			SpecialMillionaire *mallionaire_logic = World::GetInstWorld()->GetSceneManager()->GetSpecialMillionaire(this->GetFBKeyByRoomIndex(0), true);
			if (NULL != mallionaire_logic)
			{
				mallionaire_logic->OnActivityStatusChange(as->status);

				if (ACTIVITY_STATUS_OPEN == as->status)
				{
					unsigned int now_sce = static_cast<unsigned int>(EngineAdapter::Instance().Time());
					m_next_millionaire_refresh_box_time = now_sce;

					const OtherCfg *other_cfg = LOGIC_CONFIG->GetMillionaireConfig().GetOhterCfg();
					if (NULL != other_cfg)
					{
						m_next_millionaire_refresh_boss_time = now_sce + other_cfg->boss_first_refresh_time;
					}

					this->SendMillionaireBoxNoticeNextTime(NULL);
				}
				else if (ACTIVITY_STATUS_CLOSE == as->status)
				{
					WorldStatus::Instance().OnActivityFinish(ACTIVITY_FIND_TYPE_MILLIONAIRE);
					m_next_millionaire_refresh_box_time = 0;
					m_next_millionaire_refresh_boss_time = 0;
				}
			}
		}
		break;

	case ACTIVITY_TYPE_GUILD_BOSS:
		{
			if (ACTIVITY_STATUS_OPEN == as->status)
			{

			}
			else if (ACTIVITY_STATUS_CLOSE == as->status)
			{

			}
		}
		break;

	
	case ACTIVITY_TYPE_WANGLINGEXPLORE:
		{
			SpecialWangLingExplore *wanglingexplore_logic = World::GetInstWorld()->GetSceneManager()->GetSpecialWangLingExplore(this->GetFBKeyByRoomIndex(0), true);	
			if (NULL != wanglingexplore_logic)
			{
				wanglingexplore_logic->OnActivityStatusChange(as->status);
			}
		}
		break;

	case ACTIVITY_TYPE_TERRITORY_WAR:
		{
			for (int i = 0; i < ACTIVITY_ROOM_MAX; i++)
			{
				SpecialTerritoryWar *territorywar_logic = World::GetInstWorld()->GetSceneManager()->GetSpecialTerritoryWar(this->GetFBKeyByRoomIndex(i), true);
				if (NULL != territorywar_logic)
				{
					territorywar_logic->OnActivityStatusChange(as->status);
				}
			}

			if(ACTIVITY_STATUS_CLOSE == as->status)
			{
				WorldStatus::Instance().OnActivityFinish(ACTIVITY_FIND_TYPE_TERRITORYWAR);

				GuildRank *guild_rank = RankManager::Instance().GetGuildRank();
				if (NULL != guild_rank)
				{
					guild_rank->ReInitGuildRank(GUILD_RANK_TYPE_TERRITORYWAR);
				}

				if (0 == WorldStatus::Instance().GetOpenServerTerritoryWarID() && RandActivityManager::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OPEN_SERVER_BATTLE))
				{
					GuildID first_guild_id = INVALID_GUILD_ID;
					RankManager::Instance().GetGuildRank()->GetRankTopGuild(GUILD_RANK_TYPE_TERRITORYWAR, 1, &first_guild_id);
					if (INVALID_GUILD_ID != first_guild_id)
					{
						Guild * guild = GuildManager::Instance().GetGuild(first_guild_id);
						if (NULL != guild)
						{
							int tuanzhang = guild->GetGuildMemberManager().GetTuanZhangUid();

							UserCacheNode *user_node = UserCacheManager::Instance().GetUserNode(tuanzhang);
							if (NULL != user_node)
							{
								WorldStatus::Instance().SetOpenServerTerritoryWarID(tuanzhang);
								MailContentParam contentparam; contentparam.Reset();

								const TerritroyWarOtherCfg& other_cfg = LOGIC_CONFIG->GetTerritoryWarConfig().GetOtherCfg();
								for (int item_count = 0; item_count < other_cfg.huizhang_extra_reward_item_count && item_count < MAX_ATTACHMENT_ITEM_NUM; item_count++)
								{
									if (other_cfg.huizhang_extra_reward[item_count].num > 0)
									{
										contentparam.AddItem(other_cfg.huizhang_extra_reward[item_count].item_id, other_cfg.huizhang_extra_reward[item_count].num, other_cfg.huizhang_extra_reward[item_count].is_bind);
										LOG_QUICK12(gamelog::g_log_quick, LOG_TYPE_ACTIVITY_TERRITORYWAR, user_node->uid, user_node->user_name, NULL, user_node->level, other_cfg.huizhang_extra_reward[item_count].item_id, "Close", NULL, other_cfg.huizhang_extra_reward[item_count].num, other_cfg.huizhang_extra_reward[item_count].is_bind, 0, 0);
									}
								}

								int length_1 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_territorywar_rankreward_open_server);

								if (length_1 > 0)
								{
									MailRoute::MailToUser(IntToUid(user_node->uid), SYSTEM_MAIL_REASON_INVALID, contentparam);
								}
							}
						}
					}
				}
			}
		}
		break;

	case RAND_ACTIVITY_TYPE_UPGRADE_MOUNT_RANK:
		{
			if (ACTIVITY_STATUS_CLOSE == as->status)
			{
				this->OnRaUpgradeMountRankClose();
			}
		}
		break;

	case RAND_ACTIVITY_TYPE_UPGRADE_FOOTPRINT_RANK:
		{
			if (ACTIVITY_STATUS_CLOSE == as->status)
			{
				this->OnRaUpgradeFootprintRankClose();
			}
		}
		break;

	case RAND_ACTIVITY_TYPE_UPGRADE_WING_RANK:
		{
			if (ACTIVITY_STATUS_CLOSE == as->status)
			{
				this->OnRaUpgradeWingRankClose();
			}
		}
		break;

	case RAND_ACTIVITY_TYPE_UPGRADE_SHENGONG_RANK:
		{
			if (ACTIVITY_STATUS_CLOSE == as->status)
			{
				this->OnRaUpgradeShengongRankClose();
			}
		}
		break;

	case RAND_ACTIVITY_TYPE_UPGRADE_SHENYI_RANK:
		{
			if (ACTIVITY_STATUS_CLOSE == as->status)
			{
				this->OnRaUpgradeShenyiRankClose();
			}
		}
		break;

	case RAND_ACTIVITY_TYPE_HALO_CAPA_RANK:
		{
			if (ACTIVITY_STATUS_CLOSE == as->status)
			{
				this->OnRaHaloCapabilityRankClose();
			}
		}
		break;

	case RAND_ACTIVITY_TYPE_STONE_TOTAL_LEVEL_RANK:
		{
			if (ACTIVITY_STATUS_CLOSE == as->status)
			{
				this->OnRaStoneTotalLevelRankClose();
			}
		}
		break;

	case RAND_ACTIVITY_TYPE_XIANNV_RANK:
		{
			if (ACTIVITY_STATUS_CLOSE == as->status)
			{
				this->OnRAXianNvTotalRankClose();
			}
		}
		break;

	case RAND_ACTIVITY_TYPE_JINGLING_RANK:
		{
			if (ACTIVITY_STATUS_CLOSE == as->status)
			{
				this->OnRAJingLingTotalRankClose();
			}
		}
		break;

	case RAND_ACTIVITY_TYPE_FIGHT_MOUNT_RANK:
		{
			if (ACTIVITY_STATUS_CLOSE == as->status)
			{
				this->OnRAFightMountTotalRankClose();
			}
		}
		break;

	case RAND_ACTIVITY_TYPE_TOTAL_CAP_RANK:
		{
			if (ACTIVITY_STATUS_CLOSE == as->status)
			{
				this->OnRATotalCapRankClose();
			}
		}
		break;
		
	case ACTIVITY_TYPE_XINGZUOYIJI:
		{
			SpecialXingzuoYiji *xingzuoyiji_logic = World::GetInstWorld()->GetSceneManager()->GetSpecialXingzuoYiji(this->GetFBKeyByRoomIndex(0), true);	
			if (NULL != xingzuoyiji_logic)
			{
				xingzuoyiji_logic->OnActivityStatusChange(as->status);
			}
		}
		break;
	}
}

void ActivityShadow::OnSyncCrossActivityStatus(crossgameprotocal::CrossGameSyncActivityStatus *cgsas)
{
	if (cgsas->cross_activity_type <= CROSS_ACTIVITY_TYPE_INVALID || cgsas->cross_activity_type >= CROSS_ACTIVITY_TYPE_RESERVED) 
	{
		return;
	}

	ActivityStatus *cross_activity_status = &m_cross_activity_status[cgsas->cross_activity_type - CROSS_ACTIVITY_TYPE_INVALID];
	ActivityStatus old_cross_activity_status = *cross_activity_status;

	unsigned int delta_time_second = cgsas->cross_now_scecond - static_cast<unsigned int>(EngineAdapter::Instance().Time());

	cross_activity_status->status = cgsas->activity_status;
	cross_activity_status->activity_begin_time = cgsas->status_begin_time - delta_time_second;
	cross_activity_status->activity_end_time = cgsas->status_end_time - delta_time_second;
	cross_activity_status->data = cgsas->activity_special_param;

	if (old_cross_activity_status.status != cross_activity_status->status ||
		old_cross_activity_status.data != cross_activity_status->data)
	{
		CrossRecordManager::Instance().OnCrossActivityStatusChange(cgsas->cross_activity_type, old_cross_activity_status.status, cross_activity_status->status);
		this->OnCrossActivityStatusChange(cgsas->cross_activity_type, old_cross_activity_status.status, cross_activity_status->status, cgsas->status_end_time);
	}

	this->SyncCrossActivityStatusToUser(cgsas->cross_activity_type);
}

bool ActivityShadow::IsActivtyOpen(int activity_type)
{
	if (activity_type <= ACTIVITY_TYPE_INVALID || activity_type >= ACTIVITY_TYPE_MAX) return false;

	return ACTIVITY_STATUS_OPEN == m_activity_status[activity_type].status;
}

bool ActivityShadow::IsActivtyStandy(int activity_type)
{
	if (activity_type <= ACTIVITY_TYPE_INVALID || activity_type >= ACTIVITY_TYPE_MAX) return false;

	return ACTIVITY_STATUS_STANDY == m_activity_status[activity_type].status;
}

bool ActivityShadow::IsActivtyClose(int activity_type)
{
	if (activity_type <= ACTIVITY_TYPE_INVALID || activity_type >= ACTIVITY_TYPE_MAX) return false;

	return ACTIVITY_STATUS_CLOSE == m_activity_status[activity_type].status;
}

unsigned int ActivityShadow::GetActivityBeginTime(int activity_type)
{
	if (activity_type <= ACTIVITY_TYPE_INVALID || activity_type >= ACTIVITY_TYPE_MAX) return 0;

	return m_activity_status[activity_type].activity_begin_time;
}

unsigned int ActivityShadow::GetActivityEndTime(int activity_type)
{
	if (activity_type <= ACTIVITY_TYPE_INVALID || activity_type >= ACTIVITY_TYPE_MAX) return 0;

	return m_activity_status[activity_type].activity_end_time;
}

unsigned int ActivityShadow::GetRandActivityBeginTime(int activity_type)
{
	if (activity_type < RAND_ACTIVITY_TYPE_BEGIN || activity_type >= RAND_ACTIVITY_TYPE_END) return 0;

	return m_rand_activity_status[activity_type - RAND_ACTIVITY_TYPE_BEGIN].activity_begin_time;
}

unsigned int ActivityShadow::GetRandActivityEndTime(int activity_type)
{
	if (activity_type < RAND_ACTIVITY_TYPE_BEGIN || activity_type >= RAND_ACTIVITY_TYPE_END) return 0;

	return m_rand_activity_status[activity_type - RAND_ACTIVITY_TYPE_BEGIN].activity_end_time;
}

unsigned int ActivityShadow::GetSpecialActivityBeginTime(int special_activity_type)
{
	special_activity_type = special_activity_type - SPECIAL_ACTIVITY_TYPE_INVALID;
	if (special_activity_type <= 0 || special_activity_type >= SPECIAL_ACTIVITY_TYPE_MAX) return 0;

	return m_special_activity_status[special_activity_type].activity_begin_time;
}

unsigned int ActivityShadow::GetSpecialActivityEndTime(int special_activity_type)
{
	special_activity_type = special_activity_type - SPECIAL_ACTIVITY_TYPE_INVALID;
	if (special_activity_type <= 0 || special_activity_type >= SPECIAL_ACTIVITY_TYPE_MAX) return 0;

	return m_special_activity_status[special_activity_type].activity_end_time;
}

bool ActivityShadow::IsSpecialActivityOpen(int special_activity_type)
{
	special_activity_type = special_activity_type - SPECIAL_ACTIVITY_TYPE_INVALID;
	if (special_activity_type <= 0 || special_activity_type >= SPECIAL_ACTIVITY_TYPE_MAX) return false;

	return ACTIVITY_STATUS_OPEN == m_special_activity_status[special_activity_type].status;
}

bool ActivityShadow::IsInSpecialActivityOpenTime(int special_activity_type, unsigned int timestamp)
{
	special_activity_type = special_activity_type - SPECIAL_ACTIVITY_TYPE_INVALID;
	if (special_activity_type <= 0 || special_activity_type >= SPECIAL_ACTIVITY_TYPE_MAX) return false;

	if (m_special_activity_status[special_activity_type].activity_begin_time <= timestamp && 
		timestamp < m_special_activity_status[special_activity_type].activity_end_time)
	{
		return true;
	}

	return false;
}

bool ActivityShadow::IsInGameOpenActivityTime(unsigned int timestamp)
{
	
	return false;
}

bool ActivityShadow::IsInCombineActivityTime(unsigned int timestamp)
{
	
	return false;
}

bool ActivityShadow::IsRandActivityOpen(int rand_activity_type)
{
	rand_activity_type = rand_activity_type - RAND_ACTIVITY_TYPE_BEGIN;
	if (rand_activity_type < 0 || rand_activity_type >= RAND_ACTIVITY_TYPE_MAX) return false;

	return ACTIVITY_STATUS_OPEN == m_rand_activity_status[rand_activity_type].status;
}

bool ActivityShadow::IsInRandActivityOpenTime(int rand_activity_type, unsigned int timestamp)
{
	rand_activity_type = rand_activity_type - RAND_ACTIVITY_TYPE_BEGIN;
	if (rand_activity_type < 0 || rand_activity_type >= RAND_ACTIVITY_TYPE_MAX) return false;

	if (m_rand_activity_status[rand_activity_type].activity_begin_time <= timestamp && timestamp < m_rand_activity_status[rand_activity_type].activity_end_time)
	{
		return true;
	}

	return false;
}

bool ActivityShadow::HadOpenActivityBefore(int rand_activity_type)
{
	rand_activity_type = rand_activity_type - RAND_ACTIVITY_TYPE_BEGIN;
	if (rand_activity_type < 0 || rand_activity_type >= RAND_ACTIVITY_TYPE_MAX) return false;

	if (m_rand_activity_status[rand_activity_type].activity_begin_time > 0 && m_rand_activity_status[rand_activity_type].activity_end_time > 0)
	{
		return true;
	}

	return false;
}

void ActivityShadow::Update(unsigned long interval)
{	
	time_t now = EngineAdapter::Instance().Time();

// 	if (this->IsActivtyOpen(ACTIVITY_TYPE_MONSTER_INVADE))
// 	{
// 		if (m_next_monster_invade_time > 0 && now >= m_next_monster_invade_time)
// 		{
// 			LOGIC_CONFIG->GetMonsterInvadeConfig().RefreshAll();
// 
// 			m_next_monster_invade_time = now + LOGIC_CONFIG->GetMonsterInvadeConfig().GetRefreshIntervalS();
// 			
	// 			this->SendMonsterInvadeNoticeNextTime(NULL);
	// 
	// 			int sendlen = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_monster_invade_refresh);
	// 			if (sendlen > 0) 
	// 			{
	// 				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER);
	// 			}
	// 		}
	// 	}

	if (this->IsActivtyOpen(ACTIVITY_TYPE_MILLIONAIRE))
	{
		if (m_next_millionaire_refresh_box_time > 0 && static_cast<unsigned int>(now) > m_next_millionaire_refresh_box_time)
		{
			LOGIC_CONFIG->GetMillionaireConfig().RefreshAll();

			m_next_millionaire_refresh_box_time = static_cast<unsigned int>(now) + LOGIC_CONFIG->GetMillionaireConfig().GetRefreshIntervalS();

			this->SendMillionaireBoxNoticeNextTime(NULL);

// 			int sendlen = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_millionaire_box_refresh);
// 			if (sendlen > 0) 
// 			{
// 				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER_NOTICE);
// 			}
		}

		if (m_next_millionaire_refresh_boss_time > 0 && static_cast<unsigned int>(now) > m_next_millionaire_refresh_boss_time)
		{
			const OtherCfg *other_cfg = LOGIC_CONFIG->GetMillionaireConfig().GetOhterCfg();
			if (NULL != other_cfg && other_cfg->exp_boss_id > 0)
			{
				Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(other_cfg->scene_id, 1);
				if (NULL != scene)
				{
					MONSTERPOOL->CreateMonster(other_cfg->exp_boss_id, scene, other_cfg->boss_born_pos);
					m_next_millionaire_refresh_boss_time = 0;
					this->SendMillionaireBoxNoticeNextTime(NULL);

					int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_millionaire_boss_refresh,
						other_cfg->exp_boss_id);
					if (length > 0)
					{
						World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
					}
				}
			}
		}
	}

	if (this->IsCrossActivityOpen(CROSS_ACTIVITY_TYPE_CROSS_1V1))
	{
		unsigned int now = (unsigned int)(EngineAdapter::Instance().Time());

		if (m_cross_1v1_fight_start_time > 0 && now >= m_cross_1v1_fight_start_time + 3)
		{
			// 一轮战斗开始，就清掉匹配信息，不让再进了
			m_cross_1v1_match_map.clear();
			m_cross_1v1_fight_start_time = 0;
		}
	}

	// 神州六器，每日刷采集物
	// this->ShenzhouWeaponCalcNextFleshGatherTime(now);
		
	this->CheckGuaJiActivityReward(now);

	if (this->IsActivtyOpen(ACTIVITY_TYPE_WEEKEND_BOSS))
	{
		if (now >= m_weekend_score_next_rank_time)
		{
			m_weekend_score_next_rank_time += WeekendScoreBossInfo::RANK_INTERVAL;
			m_weekend_score_boss_info.Rank();
		}
	}
}

void ActivityShadow::OnDayChange(unsigned int old_dayid, unsigned int now_day_id)
{
	if (old_dayid != now_day_id)
	{
		m_xiuluotower_server_daily_drop_title_num_limit = CrossXiuluoTowerCommonConfig::Instance().GetCrossXiuluoServerTitleDropNumLimit();
		m_xiuluotower_server_daily_drop_mount_num_limit = CrossXiuluoTowerCommonConfig::Instance().GetCrossXiuluoServerMountDropNumLimit();
		m_xiuluotower_server_daily_gold_box_num_limit = CrossXiuluoTowerCommonConfig::Instance().GetCrossXiuluoServerGoldBoxDropNumLimit();

		m_xiuluotower_server_daily_drop_title_num = 0;
		m_xiuluotower_server_daily_drop_mount_num = 0;
		m_xiuluotower_server_daily_gold_box_num = 0;
		m_guild_battle_daily_drop_wing_num = 0;
	}
}

void ActivityShadow::OnRolePickBigCoin(Role *role, BigCoinObj *bigcoin)
{
	if (NULL == role || NULL == bigcoin) return;
	
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
SpecialZhuXieUser * ActivityShadow::GetZhuXieUser(const UserID &user_id, int world_level)
{
	SpecialZhuXieUserMapIt it = m_zhuxie_usermap.find(user_id);
	if (it == m_zhuxie_usermap.end()) // 不存在 插入新的用户
	{
		SpecialZhuXieUser zhuxie_user;
		zhuxie_user.user_id = user_id;
		
		ZhuXieTaskInfo zhuxie_task_list[ZHUXIE_TASK_MAX];
		LOGIC_CONFIG->GetZhuXieConfig().GetZhuXieTaskList(zhuxie_task_list, world_level);
		for (int i = 0; i < ZHUXIE_TASK_MAX; i++)
		{
			if (zhuxie_task_list[i].task_id > 0)
			{
				zhuxie_user.zhuxietask_list.push_back(zhuxie_task_list[i]);
			}
		}

		m_zhuxie_usermap[user_id] = zhuxie_user;
	}

	if (it == m_zhuxie_usermap.end()) it = m_zhuxie_usermap.find(user_id); 

	if (it != m_zhuxie_usermap.end())
	{
		return &it->second;
	}

	return NULL;
}

void ActivityShadow::OnUserLogin(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	if (this->IsActivtyOpen(ACTIVITY_TYPE_MONSTER_INVADE))
	{
		this->SendMonsterInvadeNoticeNextTime(role);
	}

	if (this->IsSpecialActivityOpen(SPECIAL_ACTIVITY_TYPE_COMBINE_SERVER))
	{
		this->SendCSASubActivityState(role);
	}

	if (this->IsActivtyOpen(ACTIVITY_TYPE_MILLIONAIRE))
	{
		this->SendMillionaireBoxNoticeNextTime(role);
	}

	if (this->IsActivtyOpen(ACTIVITY_TYPE_WEEKEND_BOSS))
	{
		this->SendWeekendBossInfo(role);
	}

	for (int cross_activity_type = CROSS_ACTIVITY_TYPE_INVALID + 1; cross_activity_type < CROSS_ACTIVITY_TYPE_RESERVED; ++ cross_activity_type)
	{
		this->SyncCrossActivityStatusToUser(cross_activity_type, role);
	}
}

void ActivityShadow::SendMonsterInvadeNoticeNextTime(Role *role)
{
	Protocol::SCMonsterInvadeTimeNotice scmin;
	scmin.next_monster_invade_time = static_cast<unsigned int>(m_next_monster_invade_time);

	if (NULL == role)
	{
		World::GetInstWorld()->SendToAllGateway((const char*)&scmin, sizeof(scmin));
	}
	else
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&scmin, sizeof(scmin));
	}
}

void ActivityShadow::SendMillionaireBoxNoticeNextTime(Role *role)
{
	Protocol::SCMillionaireTimeNotice scmin;
	scmin.next_millionaire_box_refresh_time = m_next_millionaire_refresh_box_time;
	scmin.next_millionaire_boss_refresh_time = m_next_millionaire_refresh_boss_time;

	if (NULL == role)
	{
		World::GetInstWorld()->SendToAllGateway((const char*)&scmin, sizeof(scmin));
	}
	else
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&scmin, sizeof(scmin));
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void ActivityShadow::OnZhuxieClose()
{
	for (SpecialZhuXieUserMapIt it = m_zhuxie_usermap.begin(); it != m_zhuxie_usermap.end(); ++it)
	{
		SpecialZhuXieUser *zhuxie_user = &(it->second);

		for (std::vector<ZhuXieTaskInfo>::iterator task_it = zhuxie_user->zhuxietask_list.begin(); task_it != zhuxie_user->zhuxietask_list.end(); ++task_it)
		{
			ZhuXieTaskInfo &taskinfo = *task_it;

			{
				// 诛邪任务日志
				if (taskinfo.IsFinish())
				{
					gamelog::g_log_roleactivity.printf(LL_INFO, "ActivityZhuxie::JoinRecord user[%d, %s], level[%d], complete_task_id[%d]",
						UidToInt(zhuxie_user->user_id), zhuxie_user->user_name, zhuxie_user->role_level, task_it->task_id);

					LOG_QUICK8(gamelog::g_log_quick, LOG_TYPE_ACTIVITY_ZHUXIE_TASK, UidToInt(zhuxie_user->user_id), zhuxie_user->user_name, NULL, zhuxie_user->role_level, task_it->task_id, NULL, NULL);
				}
			}

			if (!taskinfo.IsFinish() || taskinfo.IsFetchReward())
			{
				continue;
			}

// 			ZhuXieReward task_reward;
// 			if (!LOGIC_CONFIG->GetZhuXieConfig().GetZhuXieTaskReward(taskinfo.task_id, zhuxie_user->role_level, &task_reward))
// 			{
// 				continue;
// 			}
// 
// 			taskinfo.is_fetch_reward = 1;
// 
// 			static MailContentParam reward_mail; 
// 			reward_mail.Reset();
// 
// 			long long reward_exp = task_reward.exp;
// 			reward_exp += WorldShadow::Instance().GetWorLeveldExtraExp(it->second.role_level, reward_exp);
// 			if (reward_exp > INT_MAX)
// 			{
// 				reward_exp = INT_MAX;
// 			}
// 
// 			reward_mail.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_EXP] = static_cast<int>(reward_exp);
// 			reward_mail.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_BIND_COIN] = task_reward.bind_coin;
// 
// 			reward_mail.item_list[0].item_id = task_reward.reward_item.item_id;
// 			reward_mail.item_list[0].num = task_reward.reward_item.num;
// 			reward_mail.item_list[0].is_bind = (task_reward.reward_item.is_bind ? 1 : 0);
// 			const ItemBase *itembase = ITEMPOOL->GetItem(task_reward.reward_item.item_id);
// 			if (NULL != itembase) reward_mail.item_list[0].invalid_time = itembase->CalInvalidTime();
// 
// 			int l1 = SNPRINTF(reward_mail.subject, sizeof(reward_mail.subject), gamestring::g_zhuxie_task_reward_subject);
// 			int l2 = SNPRINTF(reward_mail.contenttxt, sizeof(reward_mail.contenttxt), gamestring::g_zhuxie_task_reward_content);
// 
// 			if (l1 > 0 && l2 > 0)
// 			{
// 				MailRoute::MailToUser(zhuxie_user->user_id, SYSTEM_MAIL_REASON_INVALID, reward_mail);
// 			}
		}
	}
}

// 这是修正前的伤害
void ActivityShadow::OnRoleHurtMonster(Role *role, Monster *monster, int hurt)
{
	if (nullptr == role || nullptr == monster || 0 == hurt)
	{
		return;
	}

	const tm *local_tm = EngineAdapter::Instance().LocalTime();
	if (nullptr == local_tm)
	{
		return;
	}

	hurt = abs(hurt);

	if (this->IsActivtyOpen(ACTIVITY_TYPE_WEEKEND_BOSS))
	{
		if (monster->GetMonsterId() == m_weekend_score_boss_info.boss_id)
		{
			int uid = role->GetUID();

			// 记录总伤害 用于排行
			long long total_hurt = 0;
			auto rank_hurt_it = m_weekend_score_boss_info.role_rank_hurt_map.find(uid);
			if (m_weekend_score_boss_info.role_rank_hurt_map.end() != rank_hurt_it)
			{
				total_hurt = rank_hurt_it->second + hurt;
			}
			else
			{
				total_hurt = hurt;
			}
			m_weekend_score_boss_info.role_rank_hurt_map[uid] = total_hurt;
		}
	}
}

void ActivityShadow::OnRoleRealHurtMonster(Role *role, Monster *monster, int hurt)
{
	if (nullptr == role || nullptr == monster || 0 == hurt)
	{
		return;
	}

	const tm *local_tm = EngineAdapter::Instance().LocalTime();
	if (nullptr == local_tm)
	{
		return;
	}

	hurt = abs(hurt);
	if (this->IsActivtyOpen(ACTIVITY_TYPE_WEEKEND_BOSS))
	{
		if (monster->GetMonsterId() == m_weekend_score_boss_info.boss_id)
		{
			int total_score = LOGIC_CONFIG->GetWeekendBossConfig().GetTotalScore();
			int score_current = LOGIC_CONFIG->GetWeekendBossConfig().GetScoreMin();

			int uid = role->GetUID();

			// 记录真实伤害 计算积分
			int total_hurt = 0;
			auto hurt_it = m_weekend_score_boss_info.role_hurt_map.find(uid);
			if (m_weekend_score_boss_info.role_hurt_map.end() != hurt_it)
			{
				total_hurt = hurt_it->second + hurt;
			}
			else
			{
				total_hurt = hurt;
			}
			m_weekend_score_boss_info.role_hurt_map[uid] = total_hurt;

			double hurt_per = (total_hurt * 1.0) / monster->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
			for (auto &it : LOGIC_CONFIG->GetWeekendBossConfig().GetBossScoreFact())
			{
				double temp_score = total_score * (hurt_per - (it.fact[0] * 0.01)) * (it.fact[1] * 0.01) + it.fact[2];
				if (temp_score > 0 && temp_score < score_current)
				{
					score_current = static_cast<int>(temp_score);
				}
			}

			// 记录积分
			int last_score = 0;
			auto score_it = m_weekend_score_boss_info.role_score_map.find(uid);
			if (m_weekend_score_boss_info.role_score_map.end() != score_it)
			{
				last_score = score_it->second;
			}
			m_weekend_score_boss_info.role_score_map[uid] = score_current;

			role->GetTianshenhuti()->AddRollScore(static_cast<int>(score_current - last_score), "ActivityWeekendBoss");
		}
	}
}

void ActivityShadow::OnKillMonster(Role *role, Monster *monster)
{
	if (NULL == role || NULL == monster)
	{
		return;
	}

	if (!this->IsActivtyOpen(ACTIVITY_TYPE_WEEKEND_BOSS))
	{
		return;
	}

	if (m_weekend_score_boss_info.boss_id == monster->GetMonsterId())
	{
		// 设置死亡状态
		m_weekend_score_boss_info.boss_status = WeekendScoreBossInfo::WEEKENDBOSS_NOT_EXIT;

		ActivityManager::Instance().OnForceToNextState(ACTIVITY_TYPE_WEEKEND_BOSS);
	}
}

void ActivityShadow::OnWeekendBossOpen()
{
	const tm *local_tm = EngineAdapter::Instance().LocalTime();
	if (nullptr != local_tm)
	{
		// 在哪张地图刷
		int scene_id = LOGIC_CONFIG->GetWeekendBossConfig().RandomSceneID(WEEKEND_BOSS_SCORE_BOSS);
		Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, 0);
		if (nullptr != scene)
		{
			WeekendBossRefreshConfig *refresh_cfg = LOGIC_CONFIG->GetWeekendBossConfig().GetBossRefreshCfg(WEEKEND_BOSS_SCORE_BOSS, scene_id);
			if (nullptr != refresh_cfg)
			{
				//刷新点
				std::random_shuffle(refresh_cfg->pos_vector.begin(), refresh_cfg->pos_vector.end());
				int world_level = WorldShadow::Instance().GetWorldLevel();
				WeekendBossBaseConfig *boss_cfg = LOGIC_CONFIG->GetWeekendBossConfig().GetBossBaseConfig(WEEKEND_BOSS_SCORE_BOSS, EngineAdapter::Instance().LocalTime()->tm_wday, world_level);
				if (nullptr != boss_cfg)
				{
					// 清空上一场数据
					m_weekend_score_boss_info.Reset();

					m_weekend_score_next_rank_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());

					m_weekend_score_boss_info.scene_id = scene_id;
					// 刷boss 只刷一个
					Monster *monster = MONSTERPOOL->CreateMonster(boss_cfg->boss_id[0], scene, refresh_cfg->pos_vector[0]);
					if (nullptr != monster)
					{
						m_weekend_score_boss_info.boss_id = boss_cfg->boss_id[0];
						m_weekend_score_boss_info.monster = monster;
						m_weekend_score_boss_info.boss_status = WeekendScoreBossInfo::WEEKENDBOSS_EXIT;
						m_weekend_score_boss_info.pos = refresh_cfg->pos_vector[0];
					}

					this->SendWeekendBossInfo();
				}
			}
		}
	}
}

void ActivityShadow::OnWeekendBossClose()
{
	if (nullptr != m_weekend_score_boss_info.monster && WeekendScoreBossInfo::WEEKENDBOSS_EXIT == m_weekend_score_boss_info.boss_status)
	{
		m_weekend_score_boss_info.monster->ForceSetDead();
	}
	m_weekend_score_boss_info.boss_status = WeekendScoreBossInfo::WEEKENDBOSS_NOT_EXIT;
	this->SendWeekendBossInfo();
	
	// 发排行奖励
	m_weekend_score_boss_info.Rank();

	int max_rank_pos = LOGIC_CONFIG->GetWeekendBossConfig().GetMaxRankPos();
	int vec_size = m_weekend_score_boss_info.person_rank_vec.size();
	int world_level = WorldShadow::Instance().GetWorldLevel();
	for (int idx = 0; idx < vec_size && idx < max_rank_pos; ++idx)
	{
		WeekendBossRankRewardConfig *rank_cfg = LOGIC_CONFIG->GetWeekendBossConfig().GetRankRewardByRankPos(world_level, idx + 1);
		if (nullptr != rank_cfg)
		{
			Role *role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_weekend_score_boss_info.person_rank_vec[idx].uid));
			if (nullptr != role)
			{
				// 在线
				role->GetKnapsack()->PutListOrMail(rank_cfg->reward_list, PUT_REASON_ITEM_LOVE_CONTRACT_REWARD);
				role->GetTianshenhuti()->AddRollScore(rank_cfg->reward_score, "ActivityWeekendBossRank");
			}
			else
			{
				// 不在线
				static MailContentParam contentparam;
				contentparam.Reset();
				int item_count = 0;

				for (; item_count < MAX_ATTACHMENT_ITEM_NUM; item_count++)
				{
					if (rank_cfg->reward_list[item_count].item_id <= 0) break;

					contentparam.item_list[item_count].item_id = rank_cfg->reward_list[item_count].item_id;
					contentparam.item_list[item_count].num = rank_cfg->reward_list[item_count].num;
					contentparam.item_list[item_count].is_bind = (rank_cfg->reward_list[item_count].is_bind) ? 1 : 0;
				}

				contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_TIANSHENHUTI_SCORE] = rank_cfg->reward_score;

				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_weekend_score_boss_rank_reward, rank_cfg->reward_score);
				if (length > 0)
				{
					MailRoute::MailToUser(IntToUid(m_weekend_score_boss_info.person_rank_vec[idx].uid), SYSTEM_MAIL_REASON_INVALID, contentparam);

					std::string item_list_str;
					ItemConfigDataListLog(item_list_str, item_count, rank_cfg->reward_list);

					gamelog::g_log_roleactivity.printf(LL_INFO, "OnWeekendBossClose  rank user[%d], rank[%d] reward_score[%d]",
						m_weekend_score_boss_info.person_rank_vec[idx].uid, idx, rank_cfg->reward_score);
				}
			}
		}
	}
}

void ActivityShadow::SendWeekendBossInfo(Role *role)
{
	static Protocol::SCWeekendBossInfo msg;
	msg.boss_type = WEEKEND_BOSS_SCORE_BOSS;
	msg.boss_count = WEEKEND_BOSS_SCORE_BOSS_NUM;

	for (int idx = 0; idx < WEEKEND_BOSS_SCORE_BOSS_NUM; ++idx)
	{
		msg.boss_info[idx].scene_id = m_weekend_score_boss_info.scene_id;
		msg.boss_info[idx].boss_id = m_weekend_score_boss_info.boss_id;
		msg.boss_info[idx].boss_status = m_weekend_score_boss_info.boss_status;
		msg.boss_info[idx].pos_x = m_weekend_score_boss_info.pos.x;
		msg.boss_info[idx].pos_y = m_weekend_score_boss_info.pos.y;
	}

	if (nullptr != role)
	{
		SEND_TO_ROLE(role, msg);
	}
	else
	{
		SEND_TO_ALLGATEWAY(msg);
	}
}

void ActivityShadow::GetWeekendBossHurtRank(Role *role)
{
	if (nullptr == role) return;

	static Protocol::SCWeekendBossPersonHurtRank cmd;
	cmd.my_hurt = 0;
	cmd.rank_count = 0;
	cmd.self_rank = 0;

	auto rank_hurt_it = m_weekend_score_boss_info.role_rank_hurt_map.find(role->GetUID());
	if (m_weekend_score_boss_info.role_rank_hurt_map.end() != rank_hurt_it)
	{
		cmd.my_hurt = rank_hurt_it->second;
	}

	int person_hurt_size = static_cast<int>(m_weekend_score_boss_info.person_rank_vec.size());
	for (int rank_pos = 0; rank_pos < Protocol::SCWeekendBossPersonHurtRank::RANK_NUM && rank_pos < person_hurt_size; ++rank_pos)
	{
		Protocol::SCWeekendBossPersonHurtRank::RankItem &rank_item = cmd.rank_list[rank_pos];

		rank_item.uid = m_weekend_score_boss_info.person_rank_vec[rank_pos].uid;
		rank_item.hurt = m_weekend_score_boss_info.person_rank_vec[rank_pos].hurt;

		UserCacheNode *user_node = UserCacheManager::Instance().GetUserNode(rank_item.uid);
		if (NULL != user_node)
		{
			F_STRNCPY(rank_item.name, user_node->user_name, sizeof(GameName));
		}

		++cmd.rank_count;

		if (rank_item.uid == role->GetUID())
		{
			cmd.self_rank = cmd.rank_count;
			cmd.my_hurt = rank_item.hurt;       // 避免跟排行榜数据不同步 
		}
	}

	SEND_TO_ROLE(role, cmd);
}

void ActivityShadow::OnRaUpgradeMountRankClose()
{
	this->OnRaUpgradeRankClose(PERSON_RANK_TYPE_MOUNT, RAND_ACTIVITY_TYPE_UPGRADE_MOUNT_RANK);
}

void ActivityShadow::OnRaUpgradeFootprintRankClose()
{
	this->OnRaUpgradeRankClose(PERSON_RANK_TYPE_FOOTPRINT, RAND_ACTIVITY_TYPE_UPGRADE_FOOTPRINT_RANK);
}

void ActivityShadow::OnRaUpgradeWingRankClose()
{
	this->OnRaUpgradeRankClose(PERSON_RANK_TYPE_WING, RAND_ACTIVITY_TYPE_UPGRADE_WING_RANK);
}

void ActivityShadow::OnRaUpgradeShengongRankClose()
{
	this->OnRaUpgradeRankClose(PERSON_RANK_TYPE_SHENGONG, RAND_ACTIVITY_TYPE_UPGRADE_SHENGONG_RANK);
}

void ActivityShadow::OnRaUpgradeShenyiRankClose()
{
	this->OnRaUpgradeRankClose(PERSON_RANK_TYPE_SHENYI, RAND_ACTIVITY_TYPE_UPGRADE_SHENYI_RANK);
}

void ActivityShadow::OnRaHaloCapabilityRankClose()
{
	this->OnRaUpgradeRankClose(PERSON_RANK_TYPE_HALO, RAND_ACTIVITY_TYPE_HALO_CAPA_RANK);
}

void ActivityShadow::OnRaStoneTotalLevelRankClose()
{
	this->OnRaUpgradeRankClose(PERSON_RANK_TYPE_STONE_TOATAL_LEVEL, RAND_ACTIVITY_TYPE_STONE_TOTAL_LEVEL_RANK);
}

void ActivityShadow::OnRAXianNvTotalRankClose()
{
	this->OnRaUpgradeRankClose(PERSON_RANK_TYPE_XIANNV_CAPABILITY, RAND_ACTIVITY_TYPE_XIANNV_RANK);
}

void ActivityShadow::OnRAJingLingTotalRankClose()
{
	this->OnRaUpgradeRankClose(PERSON_RANK_TYPE_CAPABILITY_JINGLING, RAND_ACTIVITY_TYPE_JINGLING_RANK);
}

void ActivityShadow::OnRAFightMountTotalRankClose()
{
	this->OnRaUpgradeRankClose(PERSON_RANK_TYPE_FIGHT_MOUNT, RAND_ACTIVITY_TYPE_FIGHT_MOUNT_RANK);
}

void ActivityShadow::OnRATotalCapRankClose()
{
	this->OnRaUpgradeRankClose(PERSON_RANK_TYPE_CAPABILITY_ALL, RAND_ACTIVITY_TYPE_TOTAL_CAP_RANK);
}

void ActivityShadow::OnRaUpgradeRankClose(int rank_type, int ra_type)
{
	const int GET_MAX_ROLE_NUM = 100;
	PersonRankItem user_item_list[GET_MAX_ROLE_NUM];
	int rank_count = RankManager::Instance().GetPersonRank()->GetRankTopItem(rank_type, GET_MAX_ROLE_NUM, user_item_list);
	for (int i = 0; i < rank_count && i < GET_MAX_ROLE_NUM; i++)
	{
		int seq = 0;
		int reward_item_count = 0;
		const ItemConfigData *reward_item_list = NULL;
		int cond = 100;

		const RandActivityOpenServerRewardItemConfig *cfg = NULL;
		for (int k = 1; k < RAND_ACTIVITY_OPEN_SERVER_REWARD_COUNT_MAX; k++)
		{
			cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandActivityOpenServerRewardConfig(ra_type, k);
			if (NULL == cfg || cfg->cond2 != 0) break;

			if (i < cfg->cond1 && cond > cfg->cond1)
			{
				if (user_item_list[i].flexible_int >= cfg->cond3 || ((RAND_ACTIVITY_TYPE_JINGLING_RANK == ra_type || RAND_ACTIVITY_TYPE_XIANNV_RANK == ra_type) &&
					user_item_list[i].rank_value >= cfg->cond3))
				{
					seq = cfg->seq;
					reward_item_count = cfg->reward_item_count;
					reward_item_list = cfg->reward_item_list;
					cond = cfg->cond1;
				}
			}
		}

		if (NULL != reward_item_list)
		{
			MailContentParam contentparam;
			for (int k = 0; k < reward_item_count && k < MAX_ATTACHMENT_ITEM_NUM; k++)
			{
				const ItemBase *item_base = ITEMPOOL->GetItem(reward_item_list[k].item_id);
				if (NULL != item_base)
				{
					contentparam.item_list[contentparam.item_count].item_id = reward_item_list[k].item_id;
					contentparam.item_list[contentparam.item_count].num = reward_item_list[k].num;
					contentparam.item_list[contentparam.item_count].is_bind = reward_item_list[k].is_bind;
					contentparam.item_list[contentparam.item_count].invalid_time = item_base->CalInvalidTime();
					contentparam.item_count++;
				}
			}

			int length = 0;
			switch (ra_type)
			{
			case RAND_ACTIVITY_TYPE_UPGRADE_MOUNT_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_upgrade_mount_rank_content, i + 1);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_FOOTPRINT_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_upgrade_footprint_rank_content, i + 1);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_WING_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_upgrade_wing_rank_content, i + 1);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_SHENGONG_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_upgrade_shengong_rank_content, i + 1);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_SHENYI_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_upgrade_shenyi_rank_content, i + 1);
				break;

			case RAND_ACTIVITY_TYPE_HALO_CAPA_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_halo_capability_rank_content, i + 1);
				break;

			case RAND_ACTIVITY_TYPE_STONE_TOTAL_LEVEL_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_stone_total_level_rank_content, i + 1);
				break;

			case RAND_ACTIVITY_TYPE_XIANNV_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_xiannv_cap_rank_content, i + 1);
				break;

			case RAND_ACTIVITY_TYPE_JINGLING_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_jingling_cap_rank_content, i + 1);
				break;

			case RAND_ACTIVITY_TYPE_FIGHT_MOUNT_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_upgrade_fight_mount_rank_content, i + 1);
				break;

			case RAND_ACTIVITY_TYPE_TOTAL_CAP_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_total_cap_rank_content, i + 1);
				break;
			}

			if (length > 0)
			{
				MailRoute::MailToUser(user_item_list[i].user_id, SYSTEM_MAIL_REASON_INVALID, contentparam);
			}

			gamelog::g_log_roleactivity.printf(LL_INFO, "OnRaUpgradeRankClose user[%d], ra_type[%d], rank[%d] seq[%d]",
				UidToInt(user_item_list[i].user_id), ra_type, i, seq);
		}
	}
}

bool ActivityShadow::IsGuaJiActivityExtraReward(Role *role, int *extra_reward_times)
{
	if (NULL == role || NULL == extra_reward_times)
	{
		return false;
	}

	if (this->IsActivtyOpen(ACTIVITY_TYPE_GUAJI)) // 如果挂机活动开启了，并且角色在挂机场景
	{
		if (NULL != role->GetScene() && LOGIC_CONFIG->GetGuajiActivityConfig().IsGuaJiSceneID(role->GetScene()->GetSceneID()))
		{
			*extra_reward_times = LOGIC_CONFIG->GetGuajiActivityConfig().GetExtraTimes();

			return true;
		}
	}

	return false;
}

void ActivityShadow::OnCSASubActivitySyncState(gglobalprotocal::CombineServerActivitySyncState *csass)
{
	memcpy(m_csa_sub_activity_state_list, csass->sub_activity_state_list, sizeof(m_csa_sub_activity_state_list));
	this->SendCSASubActivityState(NULL);
}

bool ActivityShadow::IsCSASubActivityNoStart(int sub_type)
{
	if (sub_type <= CSA_SUB_TYPE_INVALID || sub_type >= CSA_SUB_TYPE_MAX) return false;

	return CSA_SUB_ACTIVITY_STATE_NO_START == m_csa_sub_activity_state_list[sub_type];
}

bool ActivityShadow::IsCSASubActivityOpen(int sub_type)
{
	if (sub_type <= CSA_SUB_TYPE_INVALID || sub_type >= CSA_SUB_TYPE_MAX) return false;

	return CSA_SUB_ACTIVITY_STATE_OPEN == m_csa_sub_activity_state_list[sub_type];
}

bool ActivityShadow::IsCSASubActivityFinish(int sub_type)
{
	if (sub_type <= CSA_SUB_TYPE_INVALID || sub_type >= CSA_SUB_TYPE_MAX) return false;

	return CSA_SUB_ACTIVITY_STATE_FINISH == m_csa_sub_activity_state_list[sub_type];
}


bool ActivityShadow::IsCrossActivityStandby(int cross_activity_type)
{
	if (cross_activity_type <= CROSS_ACTIVITY_TYPE_INVALID || cross_activity_type >= CROSS_ACTIVITY_TYPE_RESERVED) 
	{
		return false;
	}

	return (ACTIVITY_STATUS_STANDY == m_cross_activity_status[cross_activity_type - CROSS_ACTIVITY_TYPE_INVALID].status);
}

bool ActivityShadow::IsCrossActivityOpen(int cross_activity_type)
{
	if (cross_activity_type <= CROSS_ACTIVITY_TYPE_INVALID || cross_activity_type >= CROSS_ACTIVITY_TYPE_RESERVED) 
	{
		return false;
	}

	return (ACTIVITY_STATUS_OPEN == m_cross_activity_status[cross_activity_type - CROSS_ACTIVITY_TYPE_INVALID].status);
}

bool ActivityShadow::IsCrossActivityClose(int cross_activity_type)
{
	if (cross_activity_type <= CROSS_ACTIVITY_TYPE_INVALID || cross_activity_type >= CROSS_ACTIVITY_TYPE_RESERVED) 
	{
		return false;
	}

	return (ACTIVITY_STATUS_CLOSE == m_cross_activity_status[cross_activity_type - CROSS_ACTIVITY_TYPE_INVALID].status);
}

unsigned int ActivityShadow::GetCrossActivityBeginTime(int cross_activity_type)
{
	if (cross_activity_type <= CROSS_ACTIVITY_TYPE_INVALID || cross_activity_type >= CROSS_ACTIVITY_TYPE_RESERVED) 
	{
		return false;
	}

	return m_cross_activity_status[cross_activity_type - CROSS_ACTIVITY_TYPE_INVALID].activity_begin_time;
}

unsigned int ActivityShadow::GetCrossActivityEndTime(int cross_activity_type)
{
	if (cross_activity_type <= CROSS_ACTIVITY_TYPE_INVALID || cross_activity_type >= CROSS_ACTIVITY_TYPE_RESERVED)
	{
		return false;
	}

	return m_cross_activity_status[cross_activity_type - CROSS_ACTIVITY_TYPE_INVALID].activity_end_time;
}

CrossXiuluoTowerUser * ActivityShadow::GetCrossXiuluoTowerUser(long long uuid)
{
	CrossXiuluoTowerUserMapIt it = m_cross_xiuluo_tower_user_map.find(uuid);
	if (it == m_cross_xiuluo_tower_user_map.end())
	{
		CrossXiuluoTowerUser user;
		user.uuid = uuid;
		m_cross_xiuluo_tower_user_map[uuid] = user;
	}

	if (it == m_cross_xiuluo_tower_user_map.end())
	{
		it = m_cross_xiuluo_tower_user_map.find(uuid);
	}

	if (it != m_cross_xiuluo_tower_user_map.end())
	{
		return &it->second;
	}

	return NULL;
}

CrossXiuluoTowerUser * ActivityShadow::RandGetCrossXiuluoTowerUser(long long uuid)
{
	if (m_cross_xiuluo_tower_user_map.size() <= 0) return NULL;

	CrossXiuluoTowerUserMapIt it = m_cross_xiuluo_tower_user_map.begin();
	int advance = static_cast<int>(rand() % m_cross_xiuluo_tower_user_map.size());
	std::advance(it, advance);

	if (it->first == uuid)
	{
		// 刚好随机到要排除的
		if (it != m_cross_xiuluo_tower_user_map.begin())
		{
			-- it;
			return &it->second;
		}
		else if (++ it != m_cross_xiuluo_tower_user_map.end())
		{
			return &it->second;
		}

		return NULL;
	}
	
	return &it->second;
}

void ActivityShadow::CheckCrossXiuluoTowerRank(long long uuid)
{
	CrossXiuluoTowerUser *user = this->GetCrossXiuluoTowerUser(uuid);
	if (NULL == user) return;

	if (m_cross_xiuluo_tower_rank_count >= CROSS_ACTIVITY_XIULUO_TOWER_RANK_NUM)
	{
		m_cross_xiuluo_tower_rank_count = CROSS_ACTIVITY_XIULUO_TOWER_RANK_NUM;

		if (user->max_layer < m_cross_xiuluo_tower_rank_list[m_cross_xiuluo_tower_rank_count - 1].max_layer)
		{
			return;
		}
	}

	int temp_index = 0;
	for (temp_index = 0; temp_index < m_cross_xiuluo_tower_rank_count && temp_index < CROSS_ACTIVITY_XIULUO_TOWER_RANK_NUM; temp_index ++)
	{
		if (m_cross_xiuluo_tower_rank_list[temp_index].uuid == user->uuid)
		{
			if (m_cross_xiuluo_tower_rank_list[temp_index].max_layer == user->max_layer)
			{
				return;
			}

			break;
		}
	}

	if (temp_index >= m_cross_xiuluo_tower_rank_count)
	{
		if (m_cross_xiuluo_tower_rank_count < CROSS_ACTIVITY_XIULUO_TOWER_RANK_NUM) m_cross_xiuluo_tower_rank_count ++;
		temp_index = m_cross_xiuluo_tower_rank_count - 1;
	}

	for (int i = 0; i < m_cross_xiuluo_tower_rank_count && i < CROSS_ACTIVITY_XIULUO_TOWER_RANK_NUM; i++)
	{
		if (user->max_layer > m_cross_xiuluo_tower_rank_list[i].max_layer || m_cross_xiuluo_tower_rank_list[i].uuid <= 0)
		{
			for (int j = temp_index; j >= i + 1; j--)
			{
				m_cross_xiuluo_tower_rank_list[j] = m_cross_xiuluo_tower_rank_list[j - 1];
			}

			m_cross_xiuluo_tower_rank_list[i].uuid = uuid;
			m_cross_xiuluo_tower_rank_list[i].max_layer = user->max_layer;
			m_cross_xiuluo_tower_rank_list[i].finish_time = user->finish_time;
			m_cross_xiuluo_tower_rank_list[i].prof = user->prof;
			m_cross_xiuluo_tower_rank_list[i].camp = user->camp;
			F_STRNCPY(m_cross_xiuluo_tower_rank_list[i].user_name, user->user_name, sizeof(GameName));

			if (user->max_layer >= CROSS_ACTIVITY_XIULUO_TOWER_MAX_LAYER - 1)
			{
				user->rank_pos = i + 1;
			}

			for (int i = 0; i < CROSS_ACTIVITY_XIULUO_TOWER_MAX_LAYER; i++)
			{
				int scene_id = CrossXiuluoTowerCommonConfig::Instance().GetLayerSceneId(i);

				Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, CROSS_ACTIVITY_XIULUO_TOWER_SCENE_KEY);
				if (NULL != scene && Scene::SCENE_TYPE_CROSS_XIULUO_TOWER == scene->GetSceneType() && NULL != scene->GetSpecialLogic())
				{
					SpecialCrossXiuluoTower *xiuluo_tower = (SpecialCrossXiuluoTower *)scene->GetSpecialLogic();
					xiuluo_tower->RefreshXiuluoTowerRankInfo();
				}
			}

			break;
		}
	}
}

int ActivityShadow::GetCrossXiuluoTowerRankList(Protocol::SCCrossXiuluoTowerRankInfo::RankInfo rank_list[CROSS_ACTIVITY_XIULUO_TOWER_RANK_NUM])
{
	for (int i = 0; i < m_cross_xiuluo_tower_rank_count && i < CROSS_ACTIVITY_XIULUO_TOWER_RANK_NUM; i++)
	{
		rank_list[i].finish_time = static_cast<unsigned short>(m_cross_xiuluo_tower_rank_list[i].finish_time);
		rank_list[i].max_layer = static_cast<short>(m_cross_xiuluo_tower_rank_list[i].max_layer);
		F_STRNCPY(rank_list[i].user_name, m_cross_xiuluo_tower_rank_list[i].user_name, sizeof(GameName));
		rank_list[i].prof = m_cross_xiuluo_tower_rank_list[i].prof;
		rank_list[i].camp = m_cross_xiuluo_tower_rank_list[i].camp;
	}

	return m_cross_xiuluo_tower_rank_count;
}

const int ActivityShadow::GetCrossXiuluoTowerServerDropMountNumLimit()
{
	if (0 == m_xiuluotower_server_daily_drop_mount_num_limit)
	{
		m_xiuluotower_server_daily_drop_mount_num_limit = CrossXiuluoTowerCommonConfig::Instance().GetCrossXiuluoServerMountDropNumLimit();
	}

	return m_xiuluotower_server_daily_drop_mount_num_limit;
}

const int ActivityShadow::GetCrossXiuluoTowerServerDropTitleNumLimit()
{
	if (0 == m_xiuluotower_server_daily_drop_title_num_limit)
	{
		m_xiuluotower_server_daily_drop_title_num_limit = CrossXiuluoTowerCommonConfig::Instance().GetCrossXiuluoServerTitleDropNumLimit();
	}

	return m_xiuluotower_server_daily_drop_title_num_limit;
}

const int ActivityShadow::GetCrossXiuluoTowerServerDropGoldBoxNumLimit()
{
	if (0 == m_xiuluotower_server_daily_gold_box_num_limit)
	{
		m_xiuluotower_server_daily_gold_box_num_limit = CrossXiuluoTowerCommonConfig::Instance().GetCrossXiuluoServerGoldBoxDropNumLimit();
	}

	return m_xiuluotower_server_daily_gold_box_num_limit;
}

CrossActivity1v1FightUnit* ActivityShadow::GetCross1v1FightMatchUnit(long long uuid)
{
	std::map<long long, CrossActivity1v1FightUnit>::iterator iter = m_cross_1v1_match_map.find(uuid);
	if (iter == m_cross_1v1_match_map.end())
	{
		return NULL;
	}

	return &iter->second;
}

void ActivityShadow::OnCross1v1MatchInfo(crossgameprotocal::CrossGameSyncCross1v1MatchInfo *cgscmi)
{
	m_cross_1v1_match_map.clear();

	// 战斗开始时间只有匹配成功后才能赋值
	m_cross_1v1_fight_start_time = (unsigned int)(EngineAdapter::Instance().Time()) + Cross1V1CommonConfig::Instance().GetFightWaitTime();
	m_cross_1v1_last_match_time = (unsigned int)(EngineAdapter::Instance().Time());
	m_cross_1v1_next_match_time = (unsigned int)(EngineAdapter::Instance().Time()) + cgscmi->m_next_match_left_time;
	
	for (int i = 0; i < cgscmi->unit_count && i < crossgameprotocal::CrossGameSyncCross1v1MatchInfo::MAX_FIGHT_UNIT_COUNT; ++i)
	{
		CrossActivity1v1FightUnit &unit = cgscmi->fight_unit_list[i];

		if (unit.uuid1 > 0 && unit.uuid2 > 0)
		{
			m_cross_1v1_match_map[unit.uuid1] = unit;
			m_cross_1v1_match_map[unit.uuid2] = unit;
		}
	}
}

void ActivityShadow::CrossActivityForceNextState(int activity_type)
{
	crossgameprotocal::GameCrossActivityForceNextState gcafns;
	gcafns.activity_type = activity_type;
	InternalComm::Instance().SendToCross((const char *)&gcafns, sizeof(gcafns));
}

void ActivityShadow::OnGuaJiActivityOpen()
{
	m_guaji_reward_next_timetamp = EngineAdapter::Instance().Time() + LOGIC_CONFIG->GetGuajiActivityConfig().GetRewardInterval();
}

void ActivityShadow::OnGuaJiActivityClose()
{
	m_guaji_reward_next_timetamp = 0;
}

void ActivityShadow::CheckGuaJiActivityReward(time_t now_second)
{
	if (!this->IsActivtyOpen(ACTIVITY_TYPE_GUAJI))
	{
		return;
	}
	
	if (0 != m_guaji_reward_next_timetamp && now_second >= m_guaji_reward_next_timetamp)
	{
		m_guaji_reward_next_timetamp = EngineAdapter::Instance().Time() + LOGIC_CONFIG->GetGuajiActivityConfig().GetRewardInterval();

		const int scene_count = LOGIC_CONFIG->GetGuajiActivityConfig().GetGuaJiSceneIdCount();
		
		for (int j = 0; j < scene_count; ++ j)
		{
			const int scene_id = LOGIC_CONFIG->GetGuajiActivityConfig().GetGuaJiSceneIdByIndex(j);

			Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, 0);
			if (NULL != scene)
			{
				for (int i = 0; i < static_cast<int>(scene->RoleNum()); ++ i)
				{
					Role *role = scene->GetRoleByIndex(i);
					if (NULL != role)
					{
						int reward_xianhun = (role->GetLevel() * role->GetLevel() + 70 * role->GetLevel() + 10000) / 60;
						role->AddXianhun(reward_xianhun, "GuajiActivityReward");
					}
				}
			}
		}
	}
}

void ActivityShadow::SendCSASubActivityState(Role *role)
{
	static Protocol::SCCSASubActivityState csasas;
	memcpy(csasas.sub_activity_state_list, m_csa_sub_activity_state_list, sizeof(csasas.sub_activity_state_list));

	if (NULL != role)
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&csasas, sizeof(csasas));
	}
	else
	{
		World::GetInstWorld()->SendToAllGateway((const char *)&csasas, sizeof(csasas));
	}
}

void ActivityShadow::SyncCrossActivityStatusToUser(int cross_activity_type, Role *user)
{
	if (cross_activity_type <= CROSS_ACTIVITY_TYPE_INVALID || cross_activity_type >= CROSS_ACTIVITY_TYPE_RESERVED) 
	{
		return;
	}

	ActivityStatus *cross_activity_status = &m_cross_activity_status[cross_activity_type - CROSS_ACTIVITY_TYPE_INVALID];

	static Protocol::SCActivityStatus as;
	as.activity_type = static_cast<short>(cross_activity_type);
	as.status = static_cast<char>(cross_activity_status->status);
	as.is_broadcast = (NULL == user ? 1 : 0);
	as.next_status_switch_time = cross_activity_status->activity_end_time;

	if (NULL == user)
	{
		World::GetInstWorld()->SendToAllGateway((const char*)&as, sizeof(as));
	}
	else
	{
		EngineAdapter::Instance().NetSend(user->GetNetId(), (const char*)&as, sizeof(as));
	}
}

void ActivityShadow::OnCrossActivityStatusChange(int cross_activity_type, int from_status, int to_status, unsigned int end_time)
{
	if (ACTIVITY_STATUS_OPEN == to_status)  // 只在开启的时候清理，在活动结束时不清理，因为活动结束后还需要用到，自己在用完后调用DeleteCrossUserInfoOnBack接口
	{
		m_syncuserinfo_onback_map.clear();
	}

	switch (cross_activity_type)
	{
	case CROSS_ACTIVITY_TYPE_CROSS_XIULUO_TOWER:
	{
		if (ACTIVITY_STATUS_OPEN == to_status)
		{
			m_cross_xiuluo_tower_user_map.clear();
			m_cross_xiuluo_tower_rank_count = 0;
			memset(m_cross_xiuluo_tower_rank_list, 0, sizeof(m_cross_xiuluo_tower_rank_list));
			m_cross_xiuluo_tower_max_layer = 0;
		}
		else if (ACTIVITY_STATUS_CLOSE == to_status)
		{
			static crossgameprotocal::GameCrossSyncXiuluoTowerResult gcsxltr;
			gcsxltr.user_result_count = 0;

			for (CrossXiuluoTowerUserMapIt it = m_cross_xiuluo_tower_user_map.begin(); it != m_cross_xiuluo_tower_user_map.end(); it++)
			{
				if (gcsxltr.user_result_count >= crossgameprotocal::XIULUO_TOWER_USER_RESULT_MAX)
				{
					break;
				}

				gcsxltr.user_result_list[gcsxltr.user_result_count].uuid = it->second.uuid;
				gcsxltr.user_result_list[gcsxltr.user_result_count].max_layer = static_cast<char>(it->second.max_layer);
				gcsxltr.user_result_list[gcsxltr.user_result_count].rank_pos = it->second.rank_pos;
				gcsxltr.user_result_list[gcsxltr.user_result_count].kill_role_count = it->second.kill_role_count;
				gcsxltr.user_result_list[gcsxltr.user_result_count].kill_boss_count = it->second.kill_boss_count;
				gcsxltr.user_result_list[gcsxltr.user_result_count].user_level = it->second.level;
				gcsxltr.user_result_list[gcsxltr.user_result_count].reward_cross_honor = it->second.kill_reward_cross_honor + it->second.score_reward_cross_honor;

				++gcsxltr.user_result_count;
			}

			int senlen = sizeof(gcsxltr) - (crossgameprotocal::XIULUO_TOWER_USER_RESULT_MAX - gcsxltr.user_result_count) * sizeof(gcsxltr.user_result_list[0]);
			InternalComm::Instance().SendToCross((const char*)&gcsxltr, senlen);
		}

		for (int i = 0; i < CROSS_ACTIVITY_XIULUO_TOWER_MAX_LAYER; i++)
		{
			int scene_id = CrossXiuluoTowerCommonConfig::Instance().GetLayerSceneId(i);

			SpecialCrossXiuluoTower *xiuluo_tower = World::GetInstWorld()->GetSceneManager()->GetSpecialCrossXiuluoTower(scene_id, CROSS_ACTIVITY_XIULUO_TOWER_SCENE_KEY, true);
			if (NULL != xiuluo_tower)
			{
				xiuluo_tower->OnActivityStatusChange(to_status);
			}
		}

		if (ACTIVITY_STATUS_CLOSE == to_status)
		{
			m_cross_xiuluo_tower_user_map.clear();
			m_cross_xiuluo_tower_rank_count = 0;
			memset(m_cross_xiuluo_tower_rank_list, 0, sizeof(m_cross_xiuluo_tower_rank_list));
			m_cross_xiuluo_tower_max_layer = 0;
		}
	}
	break;

	case CROSS_ACTIVITY_TYPE_CROSS_1V1:
	{
		if (ACTIVITY_STATUS_OPEN == to_status)
		{
			m_cross_1v1_match_map.clear();
			m_cross_1v1_last_match_time = 0;
			m_cross_1v1_fight_start_time = 0;
			m_cross_1v1_next_match_time = 0;
		}
		else if (ACTIVITY_STATUS_CLOSE == to_status)
		{
			m_cross_1v1_match_map.clear();
			m_cross_1v1_fight_start_time = 0;
			m_cross_1v1_last_match_time = 0;
			m_cross_1v1_next_match_time = 0;
		}
	}
	break;

	case CROSS_ACTIVITY_TYPE_TUANZHAN:
	{
		int scene_id = CrossTuanzhanConfig::Instance().GetOtherCfg().scene_id;

		Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, CROSS_TUANZHAN_SCENE_KEY);
		if (NULL == scene)
		{
			World::GetInstWorld()->GetSceneManager()->CreateFB(scene_id, CROSS_TUANZHAN_SCENE_KEY, &scene);
		}

		if (NULL != scene && Scene::SCENE_TYPE_CROSS_TUANZHAN == scene->GetSceneType() && NULL != scene->GetSpecialLogic())
		{
			SpecialCrossTuanzhan *cross_tuanzhan = (SpecialCrossTuanzhan *)scene->GetSpecialLogic();
			if (ACTIVITY_STATUS_OPEN == to_status)
			{
				cross_tuanzhan->OnActivityOpen();
			}
			else if (ACTIVITY_STATUS_CLOSE == to_status)
			{
				cross_tuanzhan->OnActivityClose();
			}
		}
	}
	break;

	case CROSS_ACTIVITY_TYPE_PASTURE:
	{
		int scene_id = CrossPastureConfig::Instance().GetOtherCfg().scene_id;

		Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, CROSS_PUBLIC_SCENE_KEY);
		if (NULL == scene)
		{
			World::GetInstWorld()->GetSceneManager()->CreateFB(scene_id, CROSS_PUBLIC_SCENE_KEY, &scene);
		}

		if (NULL != scene && Scene::SCENE_TYPE_CROSS_PASTURE == scene->GetSceneType() && NULL != scene->GetSpecialLogic())
		{
			SpecialCrossPasture *cross_pasture = (SpecialCrossPasture *)scene->GetSpecialLogic();
			if (ACTIVITY_STATUS_OPEN == to_status)
			{
				cross_pasture->OnActivityOpen();
			}
			else if (ACTIVITY_STATUS_CLOSE == to_status)
			{
				cross_pasture->OnActivityClose();
			}
		}
	}
	break;

	case CROSS_ACTIVITY_TYPE_CROSS_BOSS:
	{
		if (!CrossConfig::Instance().IsHiddenServer())
		{
			return;
		}

		int scene_id_list[CROSS_BOSS_SCENE_MAX] = { 0 };
		int count = CrossBossConfig::Instance().GetSceneIdList(scene_id_list);
		for (int i = 0; i < count && i < CROSS_BOSS_SCENE_MAX; ++i)
		{
			Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id_list[i], CROSS_PUBLIC_SCENE_KEY);
			if (NULL == scene)
			{
				World::GetInstWorld()->GetSceneManager()->CreateFB(scene_id_list[i], CROSS_PUBLIC_SCENE_KEY, &scene);
			}

			if (NULL != scene && Scene::SCENE_TYPE_CROSS_BOSS == scene->GetSceneType() && NULL != scene->GetSpecialLogic())
			{
				SpecialCrossBoss *cross_boss = (SpecialCrossBoss *)scene->GetSpecialLogic();
				if (ACTIVITY_STATUS_OPEN == to_status)
				{
					cross_boss->OnActivityOpen();
				}
				else if (ACTIVITY_STATUS_CLOSE == to_status)
				{
					cross_boss->OnActivityClose();
				}
			}
		}
	}
	break;

	case CROSS_ACTIVITY_TYPE_HOT_SPRING:
	{
		int scene_id = CrossHotSpringConfig::Instance().GetSceneID();

		Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, CROSS_HS_SCENE_KEY);
		if (NULL == scene)
		{
			World::GetInstWorld()->GetSceneManager()->CreateFB(scene_id, CROSS_BOSS_SCENE_KEY, &scene);
		}

		if (NULL != scene && Scene::SCENE_TYPE_HOTSPRING == scene->GetSceneType() && NULL != scene->GetSpecialLogic())
		{
			SpecialCrossHotspring *hot_spring = (SpecialCrossHotspring *)scene->GetSpecialLogic();
			hot_spring->OnActivityStatusChange(to_status);
		}
	}
	break;

	case CROSS_ACTIVITY_TYPE_SHUIJING:
	{
		if (ACTIVITY_STATUS_CLOSE == to_status)
		{
			//				WorldStatus::Instance().OnActivityFinish(ACTIVITY_FIND_TYPE_CROSS_SHUIJING);
		}

		int scene_id = CrossShuiJingConfig::Instance().GetOtherCfg().scene_id;
		Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, CROSS_PUBLIC_SCENE_KEY);
		if (NULL == scene)
		{
			World::GetInstWorld()->GetSceneManager()->CreateFB(scene_id, CROSS_PUBLIC_SCENE_KEY, &scene);
		}

		if (NULL != scene && Scene::SCENE_TYPE_CROSS_SHUIJING == scene->GetSceneType() && NULL != scene->GetSpecialLogic())
		{
			SpecialCrossShuiJing *cross_shuijing = (SpecialCrossShuiJing *)scene->GetSpecialLogic();
			if (ACTIVITY_STATUS_OPEN == to_status)
			{
				cross_shuijing->OnActivityOpen();
			}
			else if (ACTIVITY_STATUS_CLOSE == to_status)
			{
				cross_shuijing->OnActivityClose();
			}
		}
	}
	break;

	case CROSS_ACTIVITY_TYPE_CROSS_GUILDBATTLE:
	{
		m_cross_guildbattle_map.clear();

		crossgameprotocal::GameCrossGuildBattleInfoSync cmd;
		crossgameprotocal::GameCrossGuildBattleRankLogSync log_cmd;

		int scene_id_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM] = { 0 };
		CrossGuildBattleConfig::Instance().GetGuildBattleSceneIdList(scene_id_list);

		std::vector<SpecialCrossGuildBattle *> effective_special_vec;

		for (int i = 0; i < CROSS_GUILDBATTLE_MAX_SCENE_NUM; ++i)
		{
			Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id_list[i], CROSS_PUBLIC_SCENE_KEY);
			if (NULL == scene)
			{
				World::GetInstWorld()->GetSceneManager()->CreateFB(scene_id_list[i], CROSS_PUBLIC_SCENE_KEY, &scene);
			}

			if (NULL != scene && Scene::SCENE_TYPE_CROSS_GUILDBATTLE == scene->GetSceneType() && NULL != scene->GetSpecialLogic())
			{
				SpecialCrossGuildBattle *cross_guildbattle = (SpecialCrossGuildBattle *)scene->GetSpecialLogic();
				if (ACTIVITY_STATUS_OPEN == to_status)
				{
					WorldStatus::Instance().ResetCrossGuildBattleInfo();
					cross_guildbattle->OnActivityOpen();
				}
				else if (ACTIVITY_STATUS_CLOSE == to_status)
				{
					if (NULL != cross_guildbattle)
					{
						cross_guildbattle->GetGuildRankList(cmd.scene_list[i].rank_list, log_cmd.scene_list[i].rank_list);
						cross_guildbattle->OnActivityClose();

						effective_special_vec.push_back(cross_guildbattle);
					}
				}
			}
		}

		if (ACTIVITY_STATUS_OPEN == to_status)
		{
			GuildManager::Instance().OnCrossGuildBattleBegin();
		}

		if (ACTIVITY_STATUS_CLOSE == to_status && CrossConfig::Instance().IsHiddenServer())
		{
			InternalComm::Instance().SendToCross((const char *)&cmd, sizeof(cmd));
			InternalComm::Instance().SendToCross((const char *)&log_cmd, sizeof(cmd));

			// 下发日志数据给各个场景的各个玩家
			if (!effective_special_vec.empty())
			{
				Protocol::SCCrossGuildBattleGetRankInfoResp role_log_cmd;
				role_log_cmd.send_type = Protocol::SCCrossGuildBattleGetRankInfoResp::ST_ACT_END;
				memcpy(&role_log_cmd.scene_list, &log_cmd.scene_list, sizeof(role_log_cmd.scene_list));
				const int length = (int)sizeof(role_log_cmd);

				for (std::vector<SpecialCrossGuildBattle *>::iterator it = effective_special_vec.begin(); it != effective_special_vec.end(); ++it)
				{
					(*it)->SendRankLogToRole((const char *)&role_log_cmd, length);
				}
			}
		}
	}
	break;

	case CROSS_ACTIVITY_TYPE_TIANJIANG_BOSS:
	{
		if (!CrossConfig::Instance().IsHiddenServer())
		{
			return;
		}

		int scene_id_list[CROSS_TIANJIANG_BOSS_MAX_LAYER] = { 0 };
		int count = CrossTianjiangBossConfig::Instance().GetSceneIdList(scene_id_list);

		for (int i = 0; i < count && i < CROSS_BOSS_SCENE_MAX; ++i)
		{
			Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id_list[i], CROSS_PUBLIC_SCENE_KEY);
			if (NULL == scene)
			{
				World::GetInstWorld()->GetSceneManager()->CreateFB(scene_id_list[i], CROSS_PUBLIC_SCENE_KEY, &scene);
			}
		}
	}
	break;

	case CROSS_ACTIVITY_TYPE_SHENWU_BOSS:
	{
		if (!CrossConfig::Instance().IsHiddenServer())
		{
			return;
		}

		int scene_id_list[CROSS_TIANJIANG_BOSS_MAX_LAYER] = { 0 };
		int count = CrossShenwuBossConfig::Instance().GetSceneIdList(scene_id_list);

		for (int i = 0; i < count && i < CROSS_BOSS_SCENE_MAX; ++i)
		{
			Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id_list[i], CROSS_PUBLIC_SCENE_KEY);
			if (NULL == scene)
			{
				World::GetInstWorld()->GetSceneManager()->CreateFB(scene_id_list[i], CROSS_PUBLIC_SCENE_KEY, &scene);
			}
		}
	}
	break;

	case CROSS_ACTIVITY_TYPE_MINING:
	{
		int scene_id = CrossMiningConfig::Instance().GetOtherCfg().scene_id;

		Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, CROSS_PUBLIC_SCENE_KEY);
		if (NULL == scene)
		{
			World::GetInstWorld()->GetSceneManager()->CreateFB(scene_id, CROSS_PUBLIC_SCENE_KEY, &scene);
		}

		if (NULL != scene && Scene::SCENE_TYPE_CROSS_MINING == scene->GetSceneType())
		{
			SpecialCrossMining *cross_mining_match = (SpecialCrossMining *)scene->GetSpecialLogic();
			if (ACTIVITY_STATUS_OPEN == to_status)
			{
				cross_mining_match->OnActivityOpen();
				cross_mining_match->SetEndTime(end_time);
			}
			else if (ACTIVITY_STATUS_CLOSE == to_status)
			{
				cross_mining_match->OnActivityClose();

				WorldStatus::Instance().OnActivityFinish(ACTIVITY_FIND_TYPE_MINING);
			}
			else if (ACTIVITY_STATUS_STANDY == to_status)
			{
				cross_mining_match->OnActivityStandy();
			}		
		}
	}
	break;

	case CROSS_ACTIVITY_TYPE_FISHING:
	{
		SpecialCrossFishing* special_cross_fishing = World::GetInstWorld()->GetSceneManager()->GetSpecialCrossFishing(CROSS_PUBLIC_SCENE_KEY, true);
		if (special_cross_fishing != nullptr)
		{
			special_cross_fishing->OnActivityStatusChange(to_status);
			if (ACTIVITY_STATUS_OPEN == to_status)
			{
				special_cross_fishing->SetEndTime(end_time);
			}
		}

		if (ACTIVITY_STATUS_CLOSE == to_status)
		{
			WorldStatus::Instance().OnActivityFinish(ACTIVITY_FIND_TYPE_FISHING);
		}
	}
	break;
	}
}

void ActivityShadow::ShenzhouWeaponCalcNextFleshGatherTime(time_t now)
{
	if (m_shenzhou_weapon_next_refresh_gather_time != 0 && now < m_shenzhou_weapon_next_refresh_gather_time)
	{
		return;
	}

	time_t today_zero_time = GetZeroTime(now);
	time_t today_sec = now - today_zero_time;

	const ShenzhouOtherCfg &other_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetOtherCfg();
	time_t today_begin_refresh_time = today_zero_time + other_cfg.refresh_gather_begin_time * SECOND_PER_HOUR;
	time_t today_end_reflesh_time = today_zero_time + other_cfg.refresh_gather_end_time * SECOND_PER_HOUR;

	if (m_shenzhou_weapon_next_refresh_gather_time < today_begin_refresh_time)
	{
		m_shenzhou_weapon_next_refresh_gather_time = today_begin_refresh_time;

		if (now	> today_begin_refresh_time)
		{
			m_shenzhou_weapon_next_refresh_gather_time = now + (1800 - today_sec % 1800); // 计算下一次刷新时间，半小时刷一次
		}

		this->SynceShenzhouGatherInfoToAll();
	}
	else
	{
		if (now	 > m_shenzhou_weapon_next_refresh_gather_time)
		{
			this->ShenzhouWeaponReFreshGathers();

			if (m_shenzhou_weapon_next_refresh_gather_time < today_end_reflesh_time - 900)
			{
				m_shenzhou_weapon_next_refresh_gather_time = now + (1800 - today_sec % 1800); // 计算下一次刷新时间，半小时刷一次
			}
			else
			{
				// 最后一次刷新，直接将下次刷新时间设置成第二天开始刷新时间
				int next_day_refresh_interval = EngineAdapter::Instance().NextDayInterval(other_cfg.refresh_gather_begin_time, 0, 0);
				m_shenzhou_weapon_next_refresh_gather_time = now + next_day_refresh_interval;
			}
			
			this->SynceShenzhouGatherInfoToAll();
		}
	}
}

void ActivityShadow::ShenzhouWeaponReFreshGathers()
{
	std::vector<Posi> &poin_list = LOGIC_CONFIG->GetShenzhouWeaponCfg().GatherPointList();
	int point_num = static_cast<int>(poin_list.size());
	if (point_num <= 0) return;

	const ShenzhouOtherCfg &other_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetOtherCfg();
	int refresh_gather_num = other_cfg.gather_num;
	if (refresh_gather_num <= 0) return;

	if (point_num > SHENZHOU_WEAPON_MAX_MELT_GATHER_NUM)
	{
		point_num = SHENZHOU_WEAPON_MAX_MELT_GATHER_NUM;
	}

	if (refresh_gather_num > point_num)
	{
		refresh_gather_num = point_num;
	}

	static int tmp_index_list[SHENZHOU_WEAPON_MAX_MELT_GATHER_NUM]; // 下标数组
	for (int index = 0; index < SHENZHOU_WEAPON_MAX_MELT_GATHER_NUM; ++ index)
	{
		tmp_index_list[index] = index;
	}

	for (int index = 0; index < point_num; ++ index) // 打乱顺序
	{
		int rand_index = rand() % point_num;

		int tmp = tmp_index_list[index];
		tmp_index_list[index] = tmp_index_list[rand_index];
		tmp_index_list[rand_index] = tmp;
	}

	bool is_notice = false;
	for (int index = 0; index < refresh_gather_num; ++ index) // 创建采集物
	{
		int point_index = tmp_index_list[index];
		if (point_index < 0 || point_index >= point_num) continue;

		Posi gather_pos = poin_list[point_index];
		{
			Scene *cur_scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(other_cfg.gather_scene_id, 0); // 只查找普通场景，所以key用0
			if (NULL != cur_scene && cur_scene->GetMap()->Validate(Obj::OBJ_TYPE_ROLE, gather_pos.x, gather_pos.y))
			{
				GatherObj *gather_obj = new GatherObj();
				gather_obj->SetPos(gather_pos);
				gather_obj->Init(NULL, other_cfg.gather_id, other_cfg.gather_time_s * 1000, 0, true, other_cfg.gather_live_time_s);
				cur_scene->AddObj(gather_obj);
				this->ChangeShenzhouGatherNum(1);
				is_notice = true;
			}
		}
	}

	if (is_notice)
	{
		int len = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_shenzhou_gather_refresh_content, 410);
		if (len > 0) 
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, len, SYS_MSG_CENTER_ROLL);
		}
	}
}

SyncUserInfoOnBack * ActivityShadow::GetCrossUserInfoOnBack(long long uuid)
{
	SyncUserInfoOnBackMapIt it = m_syncuserinfo_onback_map.find(uuid);
	if (it == m_syncuserinfo_onback_map.end())
	{
		SyncUserInfoOnBack user;
		user.uuid = uuid;
		m_syncuserinfo_onback_map[uuid] = user;
	}

	if (it == m_syncuserinfo_onback_map.end())
	{
		it = m_syncuserinfo_onback_map.find(uuid);
	}

	if (it != m_syncuserinfo_onback_map.end())
	{
		return &it->second;
	}

	return NULL;
}

void ActivityShadow::DeleteCrossUserInfoOnBack(long long uuid)
{
	if (m_syncuserinfo_onback_map.end() != m_syncuserinfo_onback_map.find(uuid))
	{
		m_syncuserinfo_onback_map.erase(uuid);
	}
}

const CrossTeamFBUserInfo * ActivityShadow::GetCrossTeamFBUserInfo(long long uuid)
{
	CrossTeamFBUserInfoMapIt user_it = m_cross_team_fb_user_info.find(uuid);
	if (m_cross_team_fb_user_info.end() == user_it) return NULL;

	return &user_it->second;
}

void ActivityShadow::SyncCrossTeamFBRoomInfo(CrossTeamFBUserInfo info)
{
	CrossTeamFBUserInfoMapIt user_it = m_cross_team_fb_user_info.find(info.uuid);

	if (-1 == info.layer)
	{
		// 移除跨服用户
		if (m_cross_team_fb_user_info.end() == user_it)
		{
			// 用户不存在
			return;
		}

		m_cross_team_fb_user_info.erase(info.uuid);
	}
	else
	{
		if (m_cross_team_fb_user_info.end() != user_it)
		{
			// 跨服用户已存在，更新信息
			user_it->second = info;
		}
		else
		{
			m_cross_team_fb_user_info[info.uuid] = info;
		}
	}
}

void ActivityShadow::SendXiuLuoTowerAllRoleInfo()
{
	for (int i = 0; i < CROSS_ACTIVITY_XIULUO_TOWER_MAX_LAYER; i++)
	{
		int scene_id = CrossXiuluoTowerCommonConfig::Instance().GetLayerSceneId(i);

		SpecialCrossXiuluoTower *xiuluo_tower = World::GetInstWorld()->GetSceneManager()->GetSpecialCrossXiuluoTower(scene_id, CROSS_ACTIVITY_XIULUO_TOWER_SCENE_KEY);
		if (NULL != xiuluo_tower)
		{
			xiuluo_tower->SendAllRoleInfo();
		}
	}
}

void ActivityShadow::ChangeShenzhouGatherNum(int num)
{
	m_shenzhou_weapon_gather_num += num;

	if (m_shenzhou_weapon_gather_num < 0)
	{
		m_shenzhou_weapon_gather_num = 0;
	}
}

void ActivityShadow::SynceShenzhouGatherInfoToAll()
{
	const ShenzhouOtherCfg &other_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetOtherCfg();
	Scene *shenzhou_gather_scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(other_cfg.gather_scene_id, 0); // 只查找普通场景，所以key用0
	if (NULL != shenzhou_gather_scene)
	{
		for (unsigned int i = 0; i < static_cast<unsigned int>(shenzhou_gather_scene->RoleNum()); i++)
		{
			Role *temp_role = shenzhou_gather_scene->GetRoleByIndex(i);
			if (NULL != temp_role)
			{
				temp_role->GetShenzhouWeapon()->SendGatherInfo();
			}
		}
	}
}

void ActivityShadow::OnAddGuildBattleRoleScore(Role *role, int score)
{
	if (NULL == role) return;

	UniqueUserID role_id = role->GetRoleCross()->GetCrossOriginalUniqueUserID();
	CrossGuildBattleMap::iterator iter = m_cross_guildbattle_map.find(role_id);

	if (m_cross_guildbattle_map.end() == iter)
	{
		CrossGuildBattleUserInfo user_info;
		user_info.role_id = role_id;

		m_cross_guildbattle_map.insert(std::make_pair(role_id, user_info));
	}

	iter = m_cross_guildbattle_map.find(role_id);
	if (m_cross_guildbattle_map.end() == iter)
	{
		return;
	}

	iter->second.old_score = iter->second.score;
	iter->second.score += score;

	const CrossGuildBattleScoreRewardCfg *reward_cfg = CrossGuildBattleConfig::Instance().GetScoreRewardCfg(iter->second.old_score, iter->second.score);
	if (NULL != reward_cfg)
	{
		role->AddExp(reward_cfg->exp, "crossguildbattle");
		role->GetShenshou()->AddHunalingScore(reward_cfg->convert_credit);
		role->AddCrossHonor(reward_cfg->cross_honor, "ActivityShadow::OnAddGuildBattleRoleScore");
		role->GetKnapsack()->PutOrMail(reward_cfg->reward_item, PUT_REASON_CROSS_GUILDBATTLE_SCORE);
	}
}

int ActivityShadow::GetGuildBattleRoleScore(Role *role)
{
	if (NULL == role) return 0;

	CrossGuildBattleMap::iterator iter = m_cross_guildbattle_map.find(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
	if (m_cross_guildbattle_map.end() != iter)
	{
		return iter->second.score;
	}

	return 0;
}

bool ActivityShadow::IsOnTripleGuaji(Role *role)
{
	const GuajiSceneOtherCfg &other_cfg = LOGIC_CONFIG->GetGuajiSceneConfig().GetOtherCfg();
	return role->GetLevel() >= other_cfg.activity_level_limit && ActivityManager::Instance().IsActivityOpen(ACTIVITY_TYPE_TRIPLE_GUAJI) &&
			Scene::IsGuajiScene(role->GetScene()->GetSceneID());
}

void ActivityShadow::OnGetCrossTianjiangBossInfo(Role *role)
{
	static Protocol::SCCrossTianjiangBossStatusInfo cmd;

	for (CrossTianjiangBossSceneInfoMap::iterator it = m_cross_tianjiang_scene_info_map.begin(); it != m_cross_tianjiang_scene_info_map.end(); ++it)
	{
		cmd.scene_id = it->second.scene_id;
		cmd.boss_count = 0;

		CrossTianjiangBossSceneInfo &scene_info = it->second;

		for (CrossBossStatusMap::iterator boss_it = scene_info.boss_map.begin(); boss_it != scene_info.boss_map.end(); ++boss_it)
		{
			if (cmd.boss_count >= CROSS_TJ_SW_BOSS_SCENE_MONSTER_COUNT_MAX)
			{
				break;
			}

			CrossBossStatusInfo &boss_info = boss_it->second;

			cmd.boss_list[cmd.boss_count].scene_id = boss_info.scene_id;
			cmd.boss_list[cmd.boss_count].monster_id = boss_info.monster_id;
			cmd.boss_list[cmd.boss_count].status = boss_info.status;
			cmd.boss_list[cmd.boss_count].next_refresh_timestamp = boss_info.next_refresh_timestamp;

			cmd.boss_list[cmd.boss_count].kill_info_count = 0;

			if (boss_info.kill_info_count > 0 && boss_info.kill_info_count <= CROSS_TJ_SW_BOSS_KILL_LOG_COUNT)
			{
				for (int i = 0; i < boss_info.kill_info_count; ++i)
				{
					const int cur_kill_info_count = cmd.boss_list[cmd.boss_count].kill_info_count;

					cmd.boss_list[cmd.boss_count].kill_info_list[cur_kill_info_count].killer_server_id = boss_info.kill_info_list[i].killer_server_id;
					F_STRNCPY(cmd.boss_list[cmd.boss_count].kill_info_list[cur_kill_info_count].killer_name, boss_info.kill_info_list[i].killer_name, sizeof(GameName));
					cmd.boss_list[cmd.boss_count].kill_info_list[cur_kill_info_count].kill_timestamp = boss_info.kill_info_list[i].kill_timestamp;
					++cmd.boss_list[cmd.boss_count].kill_info_count;
				}
			}
			else
			{
				for (int i = boss_info.kill_info_count; i < boss_info.kill_info_count + CROSS_TJ_SW_BOSS_KILL_LOG_COUNT; ++i)
				{
					const int idx = i % CROSS_TJ_SW_BOSS_KILL_LOG_COUNT;
					const int cur_kill_info_count = cmd.boss_list[cmd.boss_count].kill_info_count;

					cmd.boss_list[cmd.boss_count].kill_info_list[cur_kill_info_count].killer_server_id = boss_info.kill_info_list[idx].killer_server_id;
					F_STRNCPY(cmd.boss_list[cmd.boss_count].kill_info_list[cur_kill_info_count].killer_name, boss_info.kill_info_list[idx].killer_name, sizeof(GameName));
					cmd.boss_list[cmd.boss_count].kill_info_list[cur_kill_info_count].kill_timestamp = boss_info.kill_info_list[idx].kill_timestamp;
					++cmd.boss_list[cmd.boss_count].kill_info_count;
				}
			}

			++cmd.boss_count;
		}

		int send_len = UNSTD_OFFSETOFF(Protocol::SCCrossTianjiangBossStatusInfo, boss_list) + cmd.boss_count * sizeof(cmd.boss_list[0]);

		if (nullptr != role)
		{
			EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&cmd, send_len);
		}
		else
		{
			World::GetInstWorld()->SendToAllGateway((const char *)&cmd, send_len);
		}
	}
}

void ActivityShadow::OnSyncCrossTianjiangBossInfo(CrossBossStatusInfo *sync_boss_info)
{
	if (nullptr == sync_boss_info)
	{
		return;
	}
	
	CrossTianjiangBossSceneInfoMap::iterator scene_it = m_cross_tianjiang_scene_info_map.find(sync_boss_info->scene_id);

	if (scene_it == m_cross_tianjiang_scene_info_map.end())
	{
		CrossTianjiangBossSceneInfo scene_info;

		scene_info.scene_id = sync_boss_info->scene_id;

		m_cross_tianjiang_scene_info_map.insert(std::make_pair(sync_boss_info->scene_id, scene_info));
	}

	scene_it = m_cross_tianjiang_scene_info_map.find(sync_boss_info->scene_id);

	if (scene_it != m_cross_tianjiang_scene_info_map.end())
	{
		CrossTianjiangBossSceneInfo &scene_info = scene_it->second;

		CrossBossStatusMap::iterator boss_it = scene_info.boss_map.find(sync_boss_info->monster_id);

		if (boss_it == scene_info.boss_map.end())
		{
			CrossBossStatusInfo boss_info;

			boss_info.scene_id = sync_boss_info->scene_id;
			boss_info.monster_id = sync_boss_info->monster_id;

			scene_info.boss_map.insert(std::make_pair(boss_info.monster_id, boss_info));
		}

		boss_it = scene_info.boss_map.find(sync_boss_info->monster_id);

		if (boss_it != scene_info.boss_map.end())
		{
			CrossBossStatusInfo &boss_info = boss_it->second;

			boss_info.status = sync_boss_info->status;
			boss_info.next_refresh_timestamp = sync_boss_info->next_refresh_timestamp;

			// 添加击杀记录,肯定只有一条击杀记录
			if (sync_boss_info->kill_info_count > 0 && 0 == sync_boss_info->status)
			{
				int insert_idx = boss_info.kill_info_count % CROSS_TJ_SW_BOSS_KILL_LOG_COUNT;

				boss_info.kill_info_list[insert_idx].killer_server_id = sync_boss_info->kill_info_list[0].killer_server_id;
				F_STRNCPY(boss_info.kill_info_list[insert_idx].killer_name, sync_boss_info->kill_info_list[0].killer_name, sizeof(GameName));
				boss_info.kill_info_list[insert_idx].kill_timestamp = sync_boss_info->kill_info_list[0].kill_timestamp;

				++boss_info.kill_info_count;
			}
		}
	}
}

void ActivityShadow::OnGetCrossShenwuBossInfo(Role *role)
{
	static Protocol::SCCrossShenwuBossStatusInfo cmd;

	for (CrossShenwBossSceneInfoMap::iterator it = m_cross_shenwu_scene_info_map.begin(); it != m_cross_shenwu_scene_info_map.end(); ++it)
	{
		cmd.scene_id = it->second.scene_id;
		cmd.boss_count = 0;

		CrossShenwuBossSceneInfo &scene_info = it->second;

		for (CrossBossStatusMap::iterator boss_it = scene_info.boss_map.begin(); boss_it != scene_info.boss_map.end(); ++boss_it)
		{
			if (cmd.boss_count >= CROSS_TJ_SW_BOSS_SCENE_MONSTER_COUNT_MAX)
			{
				break;
			}

			CrossBossStatusInfo &boss_info = boss_it->second;

			cmd.boss_list[cmd.boss_count].scene_id = boss_info.scene_id;
			cmd.boss_list[cmd.boss_count].monster_id = boss_info.monster_id;
			cmd.boss_list[cmd.boss_count].status = boss_info.status;
			cmd.boss_list[cmd.boss_count].next_refresh_timestamp = boss_info.next_refresh_timestamp;

			cmd.boss_list[cmd.boss_count].kill_info_count = 0;

			if (boss_info.kill_info_count > 0 && boss_info.kill_info_count <= CROSS_TJ_SW_BOSS_KILL_LOG_COUNT)
			{
				for (int i = 0; i < boss_info.kill_info_count; ++i)
				{
					const int cur_kill_info_count = cmd.boss_list[cmd.boss_count].kill_info_count;

					cmd.boss_list[cmd.boss_count].kill_info_list[cur_kill_info_count].killer_server_id = boss_info.kill_info_list[i].killer_server_id;
					F_STRNCPY(cmd.boss_list[cmd.boss_count].kill_info_list[cur_kill_info_count].killer_name, boss_info.kill_info_list[i].killer_name, sizeof(GameName));
					cmd.boss_list[cmd.boss_count].kill_info_list[cur_kill_info_count].kill_timestamp = boss_info.kill_info_list[i].kill_timestamp;
					++cmd.boss_list[cmd.boss_count].kill_info_count;
				}
			}
			else
			{
				for (int i = boss_info.kill_info_count; i < boss_info.kill_info_count + CROSS_TJ_SW_BOSS_KILL_LOG_COUNT; ++i)
				{
					const int idx = i % CROSS_TJ_SW_BOSS_KILL_LOG_COUNT;
					const int cur_kill_info_count = cmd.boss_list[cmd.boss_count].kill_info_count;

					cmd.boss_list[cmd.boss_count].kill_info_list[cur_kill_info_count].killer_server_id = boss_info.kill_info_list[idx].killer_server_id;
					F_STRNCPY(cmd.boss_list[cmd.boss_count].kill_info_list[cur_kill_info_count].killer_name, boss_info.kill_info_list[idx].killer_name, sizeof(GameName));
					cmd.boss_list[cmd.boss_count].kill_info_list[cur_kill_info_count].kill_timestamp = boss_info.kill_info_list[idx].kill_timestamp;
					++cmd.boss_list[cmd.boss_count].kill_info_count;
				}
			}

			++cmd.boss_count;
		}

		int send_len = UNSTD_OFFSETOFF(Protocol::SCCrossShenwuBossStatusInfo, boss_list) + cmd.boss_count * sizeof(cmd.boss_list[0]);

		if (nullptr != role)
		{
			EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&cmd, send_len);
		}
		else
		{
			World::GetInstWorld()->SendToAllGateway((const char *)&cmd, send_len);
		}
	}
}

void ActivityShadow::OnSyncCrossShenwuBossInfo(CrossBossStatusInfo *sync_boss_info)
{
	if (nullptr == sync_boss_info)
	{
		return;
	}

	CrossShenwBossSceneInfoMap::iterator scene_it = m_cross_shenwu_scene_info_map.find(sync_boss_info->scene_id);

	if (scene_it == m_cross_shenwu_scene_info_map.end())
	{
		CrossShenwuBossSceneInfo scene_info;

		scene_info.scene_id = sync_boss_info->scene_id;

		m_cross_shenwu_scene_info_map.insert(std::make_pair(sync_boss_info->scene_id, scene_info));
	}

	scene_it = m_cross_shenwu_scene_info_map.find(sync_boss_info->scene_id);

	if (scene_it != m_cross_shenwu_scene_info_map.end())
	{
		CrossShenwuBossSceneInfo &scene_info = scene_it->second;

		CrossBossStatusMap::iterator boss_it = scene_info.boss_map.find(sync_boss_info->monster_id);

		if (boss_it == scene_info.boss_map.end())
		{
			CrossBossStatusInfo boss_info;

			boss_info.scene_id = sync_boss_info->scene_id;
			boss_info.monster_id = sync_boss_info->monster_id;

			scene_info.boss_map.insert(std::make_pair(boss_info.monster_id, boss_info));
		}

		boss_it = scene_info.boss_map.find(sync_boss_info->monster_id);

		if (boss_it != scene_info.boss_map.end())
		{
			CrossBossStatusInfo &boss_info = boss_it->second;

			boss_info.status = sync_boss_info->status;
			boss_info.next_refresh_timestamp = sync_boss_info->next_refresh_timestamp;

			// 添加击杀记录,肯定只有一条击杀记录
			if (sync_boss_info->kill_info_count > 0 && 0 == sync_boss_info->status)
			{
				int insert_idx = boss_info.kill_info_count % CROSS_TJ_SW_BOSS_KILL_LOG_COUNT;

				boss_info.kill_info_list[insert_idx].killer_server_id = sync_boss_info->kill_info_list[0].killer_server_id;
				F_STRNCPY(boss_info.kill_info_list[insert_idx].killer_name, sync_boss_info->kill_info_list[0].killer_name, sizeof(GameName));
				boss_info.kill_info_list[insert_idx].kill_timestamp = sync_boss_info->kill_info_list[0].kill_timestamp;

				++boss_info.kill_info_count;
			}
		}
	}
}

void ActivityShadow::OnCrossShenwuBossCanEnterNotice(Role *role)
{
	Protocol::SCCrossShenwuBossCanEnterNotice pro;
	pro.boss_id = 0;

	bool send_notice = false;			//只有boss活着才给客户端发提醒
	if (nullptr != role)
	{
		const CrossShenwuBossOtherCfg &other_cfg = CrossShenwuBossConfig::Instance().GetOtherCfg();
		if (!other_cfg.is_open)
		{
			return;
		}

		// 检查时间
		const tm *local_time = EngineAdapter::Instance().LocalTime();
		if (nullptr != local_time)
		{
			if ((local_time->tm_hour < other_cfg.open_time / 100) || (local_time->tm_hour == other_cfg.open_time / 100 && local_time->tm_min < other_cfg.open_time % 100))
			{
				return;
			}

			if ((local_time->tm_hour > other_cfg.close_time / 100) || (local_time->tm_hour == other_cfg.close_time / 100 && local_time->tm_min > other_cfg.close_time % 100))
			{
				return;
			}
		}

		//疲劳值满了
		const int cur_weary_val = role->GetRoleCross()->GetCrossShenwuBossWearyVal();
		const int buy_weary_val_limit = role->GetRoleCross()->GetCrossShenwuBossBuyWearyValLimit();
		if (cur_weary_val >= buy_weary_val_limit + other_cfg.free_weary_val_limit)
		{
			return;
		}

		for (const auto &info : m_cross_shenwu_scene_info_map)
		{
			for (const auto &boss_status : info.second.boss_map)
			{
				int monster_id = boss_status.second.monster_id;
				const MonsterInitParam *param = MONSTERPOOL->GetMonsterParam(monster_id);
				if (nullptr != param && MonsterInitParam::MONSTER_TYPE_BOSS == param->monster_type)
				{
					if (1 == boss_status.second.status)
					{
						pro.boss_id = monster_id;
						send_notice = true;
						break;
					}
				}
			}

			if (send_notice)
			{
				break;
			}
		}

		if (send_notice)
		{
			EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&pro, sizeof(pro));
		}
	}
	else
	{
		for (const auto &info : m_cross_shenwu_scene_info_map)
		{
			for (const auto &boss_status : info.second.boss_map)
			{
				// 这种需要广播的，是到了时间才调用的，boss一定活着而且在刷新时间内
				int monster_id = boss_status.second.monster_id;
				const MonsterInitParam *param = MONSTERPOOL->GetMonsterParam(monster_id);
				if (nullptr != param && MonsterInitParam::MONSTER_TYPE_BOSS == param->monster_type)
				{
					pro.boss_id = boss_status.second.monster_id;
					send_notice = true;
					break;
				}
			}

			if (send_notice)
			{
				break;
			}
		}

		if (send_notice)
		{
			World::GetInstWorld()->SendToAllGateway((const char *)&pro, sizeof(pro));
		}
	}
}

void ActivityShadow::OnCrossGuildBattleSpecialTimeNotice(Role *role)
{
	Protocol::SCCrossGuildBattleSpecialTimeNotice pro;
	pro.activty_status = this->CheckCrossGuildBattleSpecialTime() ? ACTIVITY_STATUS_OPEN : ACTIVITY_STATUS_CLOSE;

	if (nullptr != role)
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&pro, sizeof(pro));
	}
	else
	{
		World::GetInstWorld()->SendToAllGateway((const char *)&pro, sizeof(pro));
	}
}

bool ActivityShadow::CheckCrossGuildBattleSpecialTime()
{
	const CrossGuildBattleOtherCfg &other_cfg = CrossGuildBattleConfig::Instance().GetOtherCfg();

	const tm *local_time = EngineAdapter::Instance().LocalTime();

	int open_hour = other_cfg.special_open_time / 100;
	int open_min = other_cfg.special_open_time % 100;
	int end_hour = other_cfg.special_end_time / 100;
	int end_min = other_cfg.special_end_time % 100;

	if (local_time->tm_hour < open_hour)
	{
		return false;
	}

	if (local_time->tm_hour > end_hour)
	{
		return false;
	}

	if (local_time->tm_hour == open_hour && local_time->tm_min < open_min)
	{
		return false;
	}

	if (local_time->tm_hour == end_hour && local_time->tm_min >= end_min)
	{
		return false;
	}

	return true;
}

bool ActivityShadow::IsCrossRandActivityOpen(int cross_rand_activity_type)
{
	if (cross_rand_activity_type < CROSS_RAND_ACTIVITY_TYPE_BEGIN || cross_rand_activity_type >= CROSS_RAND_ACTIVITY_TYPE_END)
	{
		return false;
	}

	return (ACTIVITY_STATUS_OPEN == m_cross_rand_activity_status[cross_rand_activity_type - CROSS_RAND_ACTIVITY_TYPE_BEGIN].status);
}

bool ActivityShadow::IsInCurrentCrossRandActivityOpenTime(int cross_rand_activity_type, unsigned int timestamp)
{
	if (cross_rand_activity_type < CROSS_RAND_ACTIVITY_TYPE_BEGIN || cross_rand_activity_type >= CROSS_RAND_ACTIVITY_TYPE_END)
	{
		return false;
	}

	int act_index = cross_rand_activity_type - CROSS_RAND_ACTIVITY_TYPE_BEGIN;
	return (timestamp >= m_cross_rand_activity_status[act_index].activity_begin_time && timestamp <= m_cross_rand_activity_status[act_index].activity_end_time);
}
