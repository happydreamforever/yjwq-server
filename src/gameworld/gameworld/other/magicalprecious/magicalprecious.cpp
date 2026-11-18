#include "magicalprecious.hpp"
#include "obj/character/role.h"
#include "config/logicconfigmanager.hpp"
#include "servercommon/errornum.h"
#include "servercommon/string/gameworldstr.h"
#include "magicalpreciouscfg.hpp"
#include "world.h"
#include "equipment/equipmentmanager.h"
#include "other/xiannv/xiannvmanager.hpp"
#include "other/runesystem/runesystem.hpp"
#include "item/knapsack.h"
#include "other/shop/roleshop.hpp"
#include "other/capability/capability.hpp"
#include "other/mount/mountmanager.hpp"
#include "other/fightmount/fightmountmanager.hpp"
#include "equipment/stonemananger.hpp"
#include "other/wing/wingmanager.hpp"
#include "other/halo/halomanager.hpp"
#include "other/shengong/shengongmanager.hpp"
#include "other/shenyi/shenyimanager.hpp"
#include "other/equipsuit/equipsuit.hpp"
#include "other/fb/rolepatafb.hpp"
#include "other/fb/rolefbtuitu.h"
#include "protocal/msgactivity.hpp"
#include "other/jingling/jinglingmanager.h"
#include "other/card/card.h"
#include "other/shenzhuang/shenzhuang.h"
#include "global/globalrole/globalrolemanager.hpp"
#include "global/globalrole/qingyuanglobal/qingyuanglobal.hpp"
#include "other/shenzhouweapon/shenzhouweapon.hpp"
#include "other/lieming/liemingmanager.h"
#include "other/shengesystem/shengesystem.hpp"
#include "other/shenshou/shenshou.hpp"
#include "other/chinesezodiac/chinesezodiac.hpp"
#include "other/footprint/footprint.hpp"
#include "other/greatesoldier/greatesoldier.hpp"

MagicalPrecious::MagicalPrecious() : m_role(NULL)
{
}

MagicalPrecious::~MagicalPrecious()
{

}

void MagicalPrecious::Init(Role *role, const MagicalPreciousParam &param)
{
	m_role = role;
	m_param = param;
}

void MagicalPrecious::GetInitParam(MagicalPreciousParam *param)
{
	*param = m_param;
}

void MagicalPrecious::Update(unsigned int now_second)
{
	if (m_param.current_chapter >= 0 && m_param.current_chapter < MAGICAL_PRECIOUS_CHAPTER_COUNT && m_param.chapter_invalid_time >= 0)
	{
		if (now_second > m_param.chapter_invalid_time)
		{
			//const MagicalPreciousFinishChapterRewardCfg *finshi_chapter_cfg = LOGIC_CONFIG->GetMagicalPreciousCfg().GetFinishChapterRewardCfg(m_param.current_chapter);
			//if (NULL != finshi_chapter_cfg)
			//{ 
			//	int max_reward_index = LOGIC_CONFIG->GetMagicalPreciousCfg().GetChapterMaxRewardIndex(m_param.current_chapter);
			//	if (max_reward_index > 0 && max_reward_index <= MAGICAL_PRECIOUS_MAX_REWARD_INDEX)
			//	{
			//		if (0 == (m_param.chapter_fetch_finish_reward_flag & (1 << m_param.current_chapter)))
			//		{
			//			bool is_finsh_chapter = true;
			//			for (int i = 0; i < max_reward_index; i++)
			//			{
			//				int chapter_reward_flag = i / 32;
			//				int chapter_reward_flag_index = i % 32;
			//				if (chapter_reward_flag < 0 || chapter_reward_flag >= MAGICAL_PRECIOUS_CHAPTER_FLAG_COUNT)
			//				{
			//					is_finsh_chapter = false;
			//					break;
			//				}

			//				unsigned int &chaper_flag = m_param.chapter_fetch_reward_flag[m_param.current_chapter][chapter_reward_flag];
			//				if (0 == (chaper_flag & (1 << chapter_reward_flag_index)))
			//				{
			//					is_finsh_chapter = false;
			//					break;
			//				}
			//			}

			//			if (is_finsh_chapter)
			//			{
			//				m_param.chapter_fetch_finish_reward_flag |= (1 << m_param.current_chapter);
			//				m_role->GetKnapsack()->PutListOrMail(finshi_chapter_cfg->reward_item, PUT_REASON_MAGICAL_PRECIOUS);
			//				notice_client = true;
			//			}
			//		}
			//	}
			//}

			m_param.current_chapter += 1;
			if (m_param.current_chapter >= LOGIC_CONFIG->GetMagicalPreciousCfg().GetMaxChapter())
			{
				m_param.current_chapter = LOGIC_CONFIG->GetMagicalPreciousCfg().GetMaxChapter() - 1;
			}

			m_param.chapter_invalid_time += SECOND_PER_DAY;

			this->SendMagicalPreciousAllInfo();
		}
	}
}

void MagicalPrecious::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	//if (m_param.current_chapter >= 0 && m_param.current_chapter < LOGIC_CONFIG->GetMagicalPreciousCfg().GetMaxChapter() && 
	//	m_param.current_chapter < MAGICAL_PRECIOUS_CHAPTER_COUNT && m_param.chapter_invalid_time >= 0)
	//{
	//	unsigned int pass_day = now_dayid - old_dayid;
	//	for (unsigned int i = 0; i < pass_day; ++i)
	//	{
	//		++m_param.current_chapter;
	//		m_param.chapter_invalid_time += SECOND_PER_DAY;
	//		if (m_param.current_chapter >= LOGIC_CONFIG->GetMagicalPreciousCfg().GetMaxChapter())
	//		{
	//			break;
	//		}
	//	}
	//}
}

void MagicalPrecious::OnRoleLevelChange(int level)
{
	if (m_param.current_chapter >= 0 || m_param.current_chapter == FINISH_CHAPTER_ID || 0 != m_param.chapter_invalid_time) return;

	const MagicalPreciousOtherCfg &other_cfg = LOGIC_CONFIG->GetMagicalPreciousCfg().GetOtherCfg();
	const MagicalPreciousFinishChapterRewardCfg *chapter_cfg = LOGIC_CONFIG->GetMagicalPreciousCfg().GetFinishChapterRewardCfg(0);
	if (level >= other_cfg.open_level || NULL != chapter_cfg)
	{
		m_param.current_chapter = 0;
		m_param.chapter_invalid_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + static_cast<unsigned int>(EngineAdapter::Instance().NextDayInterval(0, 0, 0));
	}
}

void MagicalPrecious::FetchMagicalPreciousReward(int reward_index, int chapter)
{
	if (chapter < 0 || chapter >= LOGIC_CONFIG->GetMagicalPreciousCfg().GetMaxChapter() || chapter >= MAGICAL_PRECIOUS_MAX_CHAPTER || chapter > m_param.current_chapter)
	{
		return;
	}

	//现在是不会失效的
	//if (m_param.chapter_invalid_time <= 0 || static_cast<unsigned int>(EngineAdapter::Instance().Time()) > m_param.chapter_invalid_time) return;

	const MagicalPreciousChapterCfg *chapter_cfg = LOGIC_CONFIG->GetMagicalPreciousCfg().GetChapterTaskCfg(chapter, reward_index);
	if (NULL != chapter_cfg)
	{
		if (this->IsFetchReward(reward_index, chapter))
		{
			return;
		}

		bool can_fetch_reward = false;
		switch (chapter_cfg->condition_type)
		{
		case CONDITION_TYPE_TOTAL_GONGJI:
		{
			if (m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_TOTAL_FANGYU:
		{
			if (m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_TOTAL_MAXHP:
		{
			if (m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_TOTAL_SHANBI:
		{
			if (m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_TOTAL_MINGZHONG:
		{
			if (m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_TOTAL_BAOJI:
		{
			if (m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_TOTAL_JIANREN:
		{
			if (m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_MOUNT_GRADE:
		{
			if (m_role->GetMountManager()->GetMountParam()->grade >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_WING_GRADE:
		{
			if (m_role->GetWing()->GetWingParam()->grade >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_HALO_GRADE:
		{
			if (m_role->GetHalo()->GetHaloParam()->grade >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_SHENGONG_GRADE:
		{
			if (m_role->GetShengong()->GetShengongParam()->grade >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_SHENYI_GRADE:
		{
			if (m_role->GetShenyi()->GetShenyiParam()->grade >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_FIGHT_MOUNT_GRADE:
		{
			if (m_role->GetFightMountManager()->GetFightMountParam()->grade >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_MOUNT_STAR:
		{
			if (static_cast<int>(m_role->GetMountManager()->GetMountParam()->star_level) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_WING_STAR:
		{
			if (static_cast<int>(m_role->GetWing()->GetWingParam()->star_level) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_HALO_STAR:
		{
			if (static_cast<int>(m_role->GetHalo()->GetHaloParam()->star_level) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;
			
		case CONDITION_TYPE_SHENGONG_STAR:
		{
			if (static_cast<int>(m_role->GetShengong()->GetShengongParam()->star_level) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_SHENYI_STAR:
		{
			if (static_cast<int>(m_role->GetShenyi()->GetShenyiParam()->star_level) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_FIGHT_MOUNT_STAR:
		{
			if (static_cast<int>(m_role->GetFightMountManager()->GetFightMountParam()->star_level) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_FOOTPRINT_GRADE:
		{
			if (m_role->GetFootPrint()->GetFootprintParam()->grade >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_ALL_CAPACITY:
		{
			if (m_role->GetCapability()->GetTotalCapability() >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_RUNESYSTER_CAPACITY:
		{
			if (m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_RUNE_SYSTEM) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_SHENGE_CAPACITY:
		{
			if (m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_SHENGE_SYSTEM) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_SHENZHOU_WEAPON_CAPACITY:
		{
			if (m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_SHENZHOU_WEAPON) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_CHINESE_ZODIAC_CAPACITY:
		{
			if (m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_CHINESE_ZODIAC) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_JINGLING_CAPACITY:
		{
			if (m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_JINGLING) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_JINGLING_CHENGZHANG:
		{
			if (m_role->GetJingLingMgr()->GetHistoryMaxChengzhang() >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_JINGLING_WUXING:
		{
			if (m_role->GetJingLingMgr()->GetHistoryMaxWuxing() >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_EQUIP_STRENGTHEN:
		{
			if (m_role->GetEquipmentManager()->GetTotalStrengthen() >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_EQUIP_STAR:
		{
			if (m_role->GetEquipmentManager()->GetTotalStarLevel() >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_EQUIP_STONE:
		{
			if (m_role->GetStoneManager()->GetTotalStoneLevel() >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_ROLE_LEVEL:
		{
			if (m_role->GetLevel() >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_XIANNV_ZIZHI_LEVEL:
		{
			if (m_role->GetXiannvManager()->GetMaxXiannvZizhi() >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_RUNETOWER_LEVEL:
		{
			if (m_role->GetRuneSystem()->GetRuneTowerPassLayer() >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_PATA_FB_LEVEL:
		{
			if (m_role->GetRolePataFB()->GetPassLevel() >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_TUITU_FB_NORMAL:
		{
			if (m_role->GetTuituFb()->IsPassFb(TUITU_FB_TYPE_NORMAL, chapter_cfg->param_a, chapter_cfg->param_b))
			{
				can_fetch_reward = true;
			}
		}
		break;

		//case CONDITION_TYPE_TUITU_FB_HARD:
		//{
		//	if (m_role->GetTuituFb()->IsPassFb(TUITU_FB_TYPE_HARD, chapter_cfg->param_a, chapter_cfg->param_b))
		//	{
		//		can_fetch_reward = true;
		//	}
		//}
		//break;

		case CONDITION_TYPE_GUILD_TASK:
		{
			if (m_param.finish_guild_task_times >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_DAILY_TASK:
		{
			if (m_param.finish_daily_task_times >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_WABAO:
		{
			if (m_param.wabao_times >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_OPEN_GUILD_BOX:
		{
			if (m_param.open_guild_box_times >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_HOTSPRING_JOIN:
		{
			if (m_param.husong_times >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_HOTSPRING_ANSWER_RIGHT:
		{
			if (m_param.hotspring_answer_right_times >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_MILLIONAIRE_BOX:
		{
			if (m_param.millionaire_box_times >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_HUSONG:
		{
			if (m_param.husong_times >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_ENTER_EXP_FB:
		{
			if (m_param.enter_exp_fb_times >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_PASS_PHASE_FB:
		{
			if (m_param.pass_phase_fb_times >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_WANGLING_TASK:
		{
			if (m_param.wangling_task_times >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_TIANJIANGCAIBAO_TASK:
		{
			if (m_param.tianjiangcaibao_task_times >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_SHUIJING_TASK:
		{
			if (m_param.shuijing_task_times >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_SHUIJING_GATHER:
		{
			if (m_param.shuijing_gather_times >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case  CONDITION_TYPE_KILL_MIKU_BOSS:
		{
			if (m_param.kill_miku_boss >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_KILL_WORLD_BOSS:
		{
			if (m_param.kill_world_boss >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_KILL_ACTIVE_BOSS:
		{
			if (m_param.kill_active_boss >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case  CONDITION_TYPE_KILL_DABAO_BOSS:
		{
			if (m_param.kill_dabao_boss >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case  CONDITION_TYPE_KILL_ROLE_IN_FIGHTING:
		{
			if (m_param.kill_other_role_in_fighting >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case  CONDITION_TYPE_MINE_TIMES:
		{
			if (m_param.mine_times >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case  CONDITION_TYPE_FISH_NUM:
		{
			if (m_param.fish_num >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_SAILING_NUM:
		{
			if (m_param.sailing_num >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_ONLINE_TIME:
		{
			if (m_role->GetOnlineTime() / 3600 >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_KILL_THREE_TYPE_BOSS:
		{
			if (m_param.kill_miku_boss + m_param.kill_world_boss + m_param.kill_active_boss >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_KILL_MONSTER_NUM:
		{
			if (m_param.kill_monster_num >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_ACTIVE_DEGREE:
		{
			if (m_param.active_degree >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case ZHUANGBEI_CONDITION_TYPE:
		{
			if (m_role->GetEquipmentManager()->IsSatisfyMagicalPrecious(chapter_cfg->param_a, chapter_cfg->param_b, chapter_cfg->param_c))
			{
				can_fetch_reward = true;
			}
		}
		break;

		case STONE_CONDITION_TYPE:
		{
			if (m_role->GetStoneManager()->IsSatisfyMagicalPrecious(chapter_cfg->param_a, chapter_cfg->param_b))
			{
				can_fetch_reward = true;
			}
		}
		break;

		case DUANZAO_CONDITION_TYPE:
		{
			if (m_role->GetEquipSuit()->IsSatisfyMagicalPrecious(chapter_cfg->param_a, chapter_cfg->param_b))
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_WEAR_EQUIPMENT:
		{
			if (m_role->GetEquipmentManager()->GetSatisfyMagicalPrecious2Count(chapter_cfg->param_b, chapter_cfg->param_c) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_COLLECT_CARD:
		{
			if (m_role->GetCard()->GetSatisfyMagicalPreciousCount(chapter_cfg->param_b) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_XIANYUAN_EQUIP_LEVEL:
		{
			if (m_role->GetShenZhuang()->GetTotalLevel() >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_WEAR_MARRY_EQUIPMENT:
		{
			GlobalRole *g_role = GlobalRoleManager::Instance().GetGlobalRole(m_role->GetUID());
			if (nullptr != g_role && g_role->GetQingyuanGlobal()->GetSatisfyMagicalPreciousEquipCount(chapter_cfg->param_b, chapter_cfg->param_c) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_COLLECT_JINGLING:
		{
			if (m_role->GetJingLingMgr()->GetPutOnJinglingCount() >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_WEAR_LEFT_GOUYU_ORDER:
		{
			if (m_role->GetEquipmentManager()->GetEquipOrder(Equipment::E_INDEX_GOUYU_LEFT) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_WEAR_RIGHT_GOUYU_ORDER:
		{
			if (m_role->GetEquipmentManager()->GetEquipOrder(Equipment::E_INDEX_GOUYU_RIGHT) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_PRECIOUS_BOSS_SCORE:
		{
			if (m_param.history_precious_boss_score >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_ACTIVE_SHENGZHOU_WEAPON:
		{
			if (m_role->GetShenzhouWeapon()->GetActiveCount() >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_XIANNV_GONGMING_LEVEL:
		{
			if (m_role->GetXiannvManager()->GetGongMingTotalLevel() >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_XIANNV_SHENGWU_LEVEL:
		{
			if (m_role->GetXiannvManager()->GetShengwuTotalLevel() >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_LIEMING_COUNT:
		{
			if (m_role->GetLieMingMgr()->GetSatisfyMagicalPreciousCount(chapter_cfg->param_b) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_SHENGE_COUNT:
		{
			if (m_role->GetShengeSystem()->GetSatisfyMagicalPreciousCount(chapter_cfg->param_b) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_SHENGZHOU_WEAPON_HUNYIN:
		{
			if (m_role->GetShenzhouWeapon()->GetSatisfyMagicalPreciousHunyinCount(chapter_cfg->param_b) >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_SHENSHOU_COUNT:
		{
			if (m_role->GetShenshou()->GetActiveCount() >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_CHINESE_ZODIAC_LEVEL:
		{
			if (m_role->GetChineseZodiac()->GetTotalLevel() >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		case CONDITION_TYPE_ACTIVE_GREATE_SOLDIER:
		{
			if (m_role->GetGreateSoldier()->GetActiveGreateSoldierCount() >= chapter_cfg->param_a)
			{
				can_fetch_reward = true;
			}
		}
		break;

		//CONDITION_TYPE_WEAR_EQUIPMENT = 103,			// 装备X件Y阶Z品质装备
		//	CONDITION_TYPE_COLLECT_CARD = 104,				// 收集X套Y品质卡牌
		//	CONDITION_TYPE_XIANYUAN_EQUIP_LEVEL = 105,		// 仙缘装备总等级达到X级
		//	CONDITION_TYPE_WEAR_MARRY_EQUIPMENT = 106,		// 穿戴X件Y阶Z品质结婚装备
		//	CONDITION_TYPE_COLLECT_JINGLING = 107,			// 集齐X个仙宠
		//	CONDITION_TYPE_WEAR_LEFT_GOUYU_LEVEL = 108,		// 穿戴X阶左勾玉
		//	CONDITION_TYPE_WEAR_RIGHT_GOUYU_LEVEL = 109,	// 穿戴X阶右勾玉
		//	CONDITION_TYPE_PRECIOUS_BOSS_SORCE = 110,		// 历史获得X秘藏积分
		//	CONDITION_TYPE_ACTIVE_SHENGZHOU_WEAPON = 111,	// 激活X个炼器
		//	CONDITION_TYPE_XIANNV_GONGMING_LEVEL = 112,		// 伙伴--共鸣总等级达到X级
		//	CONDITION_TYPE_XIANNV_SHENGWU_LEVEL = 113,		// 伙伴--神器总等级达到X级
		//	CONDITION_TYPE_LIEMING_COUNT = 114,				// 镶嵌X个Y品质命魂
		//	CONDITION_TYPE_SHENGE_COUNT = 115,				// 镶嵌X个Y品质玄图
		//	CONDITION_TYPE_SHENGZHOU_WEAPON_HUNYIN = 116,	// 镶嵌X个Y品质签文
		//	CONDITION_TYPE_SHENSHOU_COUNT = 117,			// 激活X个魔神
		//	CONDITION_TYPE_CHINESE_ZODIAC_LEVEL = 118,		// 生肖总等级达到X级

		default:
			break;
		}

		if (can_fetch_reward)
		{
			if (this->SetFetchRewardFlag(reward_index, chapter))
			{
				//m_role->GetRoleShop()->AddChestShopShengwang(chapter_cfg->shenwang_reward, "MagicalPreciousReward");
				//m_role->GetRoleShop()->AddChestShopMojing(chapter_cfg->mojing_reward, "MagicalPreciousReward");
				//m_role->GetKnapsack()->GetMoney()->AddGoldBind(chapter_cfg->bind_gold_reward, "MagicalPreciousReward");
				//m_role->GetKnapsack()->PutListOrMail(chapter_cfg->reward_item, PUT_REASON_MAGICAL_PRECIOUS);
				this->SendMagicalPreciousChapterInfo(chapter);
			}
		}
		else
		{
			m_role->NoticeNum(errornum::EN_MAGICAL_PRECIOUS_CAN_NOT_FETCHT_REWARD);
		}
	}
}

void MagicalPrecious::FetchPreciousChapterReward(int chapter)
{
	if (chapter < 0 || chapter >= MAGICAL_PRECIOUS_MAX_CHAPTER || chapter > m_param.current_chapter) return;

	int max_reward_index = LOGIC_CONFIG->GetMagicalPreciousCfg().GetChapterMaxRewardIndex(chapter);
	if (max_reward_index <= 0 || max_reward_index > MAGICAL_PRECIOUS_MAX_REWARD_INDEX)
	{
		return;
	}

	if (0 != (m_param.chapter_fetch_finish_reward_flag & (1 << chapter)))
	{
		m_role->NoticeNum(errornum::EN_MAGICAL_PRECIOUS_FETCHT_REWARD_LIMIT);
		return;
	}

	const MagicalPreciousFinishChapterRewardCfg *finshi_chapter_cfg = LOGIC_CONFIG->GetMagicalPreciousCfg().GetFinishChapterRewardCfg(chapter);
	if (NULL == finshi_chapter_cfg) return;

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(finshi_chapter_cfg->reward_item_count))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	bool is_finish_chapter = true;
	int finish_count = 0;
	for (int i = 0; i < max_reward_index; i++)
	{
		int chapter_reward_flag = i / 32;
		int chapter_reward_flag_index = i % 32;
		if (chapter_reward_flag < 0 || chapter_reward_flag >= MAGICAL_PRECIOUS_CHAPTER_FLAG_COUNT)
		{
			break;
		}

		unsigned int &chaper_flag = m_param.chapter_fetch_reward_flag[chapter][chapter_reward_flag];
		if (0 != (chaper_flag & (1 << chapter_reward_flag_index)))
		{
			++finish_count;
		}
	}

	if (finish_count >= max_reward_index - 1)
	{
		is_finish_chapter = true;
	}


	if (!is_finish_chapter)
	{
		m_role->NoticeNum(errornum::EN_MAGICAL_PRECIOUS_CAN_NOT_FETCHT_REWARD);
		return;
	}

	m_param.chapter_fetch_finish_reward_flag |= (1 << chapter);
	m_role->GetKnapsack()->PutList(finshi_chapter_cfg->reward_item_count, finshi_chapter_cfg->reward_item, PUT_REASON_MAGICAL_PRECIOUS);

	int	length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_finish_chapter,
		m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp());
	if (length > 0)
	{
		World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
	}

	//const MagicalPreciousFinishChapterRewardCfg *next_finish_chapter_cfg = LOGIC_CONFIG->GetMagicalPreciousCfg().GetFinishChapterRewardCfg(chapter + 1);
	//if (NULL != next_finish_chapter_cfg)
	//{
	//	m_param.current_chapter++;
	//	m_param.chapter_invalid_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + next_finish_chapter_cfg->valid_time;
	//}

	this->SendMagicalPreciousAllInfo();

	if (IsFinish())
	{
		//表示全部完成了
		m_param.current_chapter = FINISH_CHAPTER_ID;
	}
}

bool MagicalPrecious::IsFetchReward(int reward_index, int chapter)
{
	if (chapter < 0 || chapter >= LOGIC_CONFIG->GetMagicalPreciousCfg().GetMaxChapter() || chapter >= MAGICAL_PRECIOUS_MAX_CHAPTER || chapter > m_param.current_chapter)
	{
		return true;
	}

	int max_reward_index = LOGIC_CONFIG->GetMagicalPreciousCfg().GetChapterMaxRewardIndex(chapter);
	if (max_reward_index <= 0 || reward_index < 0 || reward_index >= max_reward_index || reward_index >= MAGICAL_PRECIOUS_MAX_REWARD_INDEX)
	{
		return true;
	}

	int chapter_reward_flag = reward_index / 32;
	int chapter_reward_flag_index = reward_index % 32;
	if (chapter_reward_flag < 0 || chapter_reward_flag >= MAGICAL_PRECIOUS_CHAPTER_FLAG_COUNT)
	{
		return true;
	}

	const unsigned int &chapter_flag = m_param.chapter_fetch_reward_flag[chapter][chapter_reward_flag];

	if (0 != (chapter_flag & (1 << chapter_reward_flag_index)))
	{
		m_role->NoticeNum(errornum::EN_MAGICAL_PRECIOUS_FETCHT_REWARD_LIMIT);
		return true;
	}

	return false;
}

bool MagicalPrecious::IsFinish()
{
	int max_chapter = LOGIC_CONFIG->GetMagicalPreciousCfg().GetMaxChapter();
	for (int i = 0; i < max_chapter && i < MAGICAL_PRECIOUS_MAX_CHAPTER; ++i)
	{
		if (0 == (m_param.chapter_fetch_finish_reward_flag & (1 << i)))
		{
			return false;
		}
	}

	return true;
}

bool MagicalPrecious::SetFetchRewardFlag(int reward_index, int chapter)
{
	if (chapter < 0 || chapter >= LOGIC_CONFIG->GetMagicalPreciousCfg().GetMaxChapter() || chapter >= MAGICAL_PRECIOUS_MAX_CHAPTER || chapter > m_param.current_chapter)
	{
		return false;
	}

	int max_reward_index = LOGIC_CONFIG->GetMagicalPreciousCfg().GetChapterMaxRewardIndex(chapter);
	if (max_reward_index <= 0 || reward_index < 0 || reward_index >= max_reward_index || reward_index >= MAGICAL_PRECIOUS_MAX_REWARD_INDEX)
	{
		return false;
	}

	int chapter_reward_flag = reward_index / 32;
	int chapter_reward_flag_index = reward_index % 32;
	if (chapter_reward_flag < 0 || chapter_reward_flag >= MAGICAL_PRECIOUS_CHAPTER_FLAG_COUNT)
	{
		return false;
	}

	unsigned int &chaper_flag = m_param.chapter_fetch_reward_flag[chapter][chapter_reward_flag];
	chaper_flag |= (1 << chapter_reward_flag_index);

	return true;
}

void MagicalPrecious::SendMagicalPreciousAllInfo()
{
	if (m_param.current_chapter < 0 || m_param.current_chapter >= LOGIC_CONFIG->GetMagicalPreciousCfg().GetMaxChapter() || m_param.current_chapter >= MAGICAL_PRECIOUS_MAX_CHAPTER)
	{
		return;
	}

	static Protocol::SCSendMagicalPreciousAllInfo cmd;
	cmd.current_chaper = m_param.current_chapter;
	cmd.chapter_invalid_time = m_param.chapter_invalid_time;
	cmd.chapter_fetch_finish_reward_flag = m_param.chapter_fetch_finish_reward_flag;

	for (int i = 0; i < MAGICAL_PRECIOUS_CHAPTER_COUNT; i++)
	{
		for (int j = 0; j < MAGICAL_PRECIOUS_CHAPTER_FLAG_COUNT; j++)
		{
			cmd.chapter_fetch_reward_flag[i][j] = m_param.chapter_fetch_reward_flag[i][j];
		}
	}

	cmd.param_list_len = 0;

	for (int i = 0; i < LOGIC_CONFIG->GetMagicalPreciousCfg().GetMaxChapter() && i < MAGICAL_PRECIOUS_CHAPTER_COUNT; ++i)
	{
		for (int j = 0; j < LOGIC_CONFIG->GetMagicalPreciousCfg().GetChapterMaxRewardIndex(i) && j < MAGICAL_PRECIOUS_CHAPTER_COUNT * MAGICAL_PRECIOUS_CHAPTER_FLAG_COUNT; j++)
		{
			const MagicalPreciousChapterCfg *chapter_cfg = LOGIC_CONFIG->GetMagicalPreciousCfg().GetChapterTaskCfg(i, j);
			if (NULL == chapter_cfg) continue;
			
			Protocol::SCSendMagicalPreciousAllInfo::ChapterParam &cha_param = cmd.param_list[cmd.param_list_len++];
			cha_param.charper = i;
			cha_param.charper_index = j;

			int &chapter_param = cha_param.param;

			switch (chapter_cfg->condition_type)
			{
			case CONDITION_TYPE_TOTAL_GONGJI:
			{
				chapter_param = m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI);
			}
			break;

			case CONDITION_TYPE_TOTAL_FANGYU:
			{
				chapter_param = m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU);
			}
			break;

			case CONDITION_TYPE_TOTAL_MAXHP:
			{
				chapter_param = m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP);
			}
			break;

			case CONDITION_TYPE_TOTAL_SHANBI:
			{
				chapter_param = m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI);
			}
			break;

			case CONDITION_TYPE_TOTAL_MINGZHONG:
			{
				chapter_param = m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG);
			}
			break;

			case CONDITION_TYPE_TOTAL_BAOJI:
			{
				chapter_param = m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI);
			}
			break;

			case CONDITION_TYPE_TOTAL_JIANREN:
			{
				chapter_param = m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN);
			}
			break;

			case CONDITION_TYPE_MOUNT_GRADE:
			{
				chapter_param = m_role->GetMountManager()->GetMountParam()->grade;
			}
			break;

			case CONDITION_TYPE_WING_GRADE:
			{
				chapter_param = m_role->GetWing()->GetWingParam()->grade;
			}
			break;

			case CONDITION_TYPE_HALO_GRADE:
			{
				chapter_param = m_role->GetHalo()->GetHaloParam()->grade;
			}
			break;

			case CONDITION_TYPE_SHENGONG_GRADE:
			{
				chapter_param = m_role->GetShengong()->GetShengongParam()->grade;
			}
			break;

			case CONDITION_TYPE_SHENYI_GRADE:
			{
				chapter_param = m_role->GetShenyi()->GetShenyiParam()->grade;
			}
			break;

			case CONDITION_TYPE_FIGHT_MOUNT_GRADE:
			{
				chapter_param = m_role->GetFightMountManager()->GetFightMountParam()->grade;
			}
			break;

			case CONDITION_TYPE_MOUNT_STAR:
			{
				chapter_param = m_role->GetMountManager()->GetMountParam()->star_level >= chapter_cfg->param_a ? 1 : 0;
			}
			break;

			case CONDITION_TYPE_WING_STAR:
			{
				chapter_param = m_role->GetWing()->GetWingParam()->star_level >= chapter_cfg->param_a ? 1 : 0;
			}
			break;

			case CONDITION_TYPE_HALO_STAR:
			{
				chapter_param = m_role->GetHalo()->GetHaloParam()->star_level >= chapter_cfg->param_a ? 1 : 0;
			}
			break;

			case CONDITION_TYPE_SHENGONG_STAR:
			{
				chapter_param = m_role->GetShengong()->GetShengongParam()->star_level >= chapter_cfg->param_a ? 1 : 0;
			}
			break;

			case CONDITION_TYPE_SHENYI_STAR:
			{
				chapter_param = m_role->GetShenyi()->GetShenyiParam()->star_level >= chapter_cfg->param_a ? 1 : 0;
			}
			break;

			case CONDITION_TYPE_FIGHT_MOUNT_STAR:
			{
				chapter_param = m_role->GetFightMountManager()->GetFightMountParam()->star_level >= chapter_cfg->param_a ? 1 : 0;
			}
			break;

			case CONDITION_TYPE_FOOTPRINT_GRADE:
			{
				chapter_param = m_role->GetFootPrint()->GetFootprintParam()->grade;
			}
			break;

			case CONDITION_TYPE_ALL_CAPACITY:
			{
				chapter_param = m_role->GetCapability()->GetTotalCapability();
			}
			break;

			case CONDITION_TYPE_RUNESYSTER_CAPACITY:
			{
				chapter_param = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_RUNE_SYSTEM);
			}
			break;

			case CONDITION_TYPE_SHENGE_CAPACITY:
			{
				chapter_param = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_SHENGE_SYSTEM);
			}
			break;

			case CONDITION_TYPE_SHENZHOU_WEAPON_CAPACITY:
			{
				chapter_param = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_SHENZHOU_WEAPON);
			}
			break;

			case CONDITION_TYPE_CHINESE_ZODIAC_CAPACITY:
			{
				chapter_param = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_CHINESE_ZODIAC);
			}
			break;

			case CONDITION_TYPE_JINGLING_CAPACITY:
			{
				chapter_param = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_JINGLING);
			}
			break;

			case CONDITION_TYPE_JINGLING_CHENGZHANG:
			{
				chapter_param = m_role->GetJingLingMgr()->GetHistoryMaxChengzhang();
			}
			break;

			case CONDITION_TYPE_JINGLING_WUXING:
			{
				chapter_param = m_role->GetJingLingMgr()->GetHistoryMaxWuxing();
			}
			break;

			case CONDITION_TYPE_EQUIP_STRENGTHEN:
			{
				chapter_param = m_role->GetEquipmentManager()->GetTotalStrengthen();
			}
			break;

			case CONDITION_TYPE_EQUIP_STAR:
			{
				chapter_param = m_role->GetEquipmentManager()->GetTotalStarLevel();
			}
			break;

			case CONDITION_TYPE_EQUIP_STONE:
			{
				chapter_param = m_role->GetStoneManager()->GetTotalStoneLevel();
			}
			break;

			case CONDITION_TYPE_ROLE_LEVEL:
			{
				chapter_param = m_role->GetLevel();
			}
			break;

			case CONDITION_TYPE_XIANNV_ZIZHI_LEVEL:
			{
				chapter_param = m_role->GetXiannvManager()->GetMaxXiannvZizhi();
			}
			break;

			case CONDITION_TYPE_RUNETOWER_LEVEL:
			{
				chapter_param = m_role->GetRuneSystem()->GetRuneTowerPassLayer();
			}
			break;

			case CONDITION_TYPE_PATA_FB_LEVEL:
			{
				chapter_param = m_role->GetRolePataFB()->GetPassLevel();
			}
			break;

			case CONDITION_TYPE_TUITU_FB_NORMAL:
			{
				chapter_param = m_role->GetTuituFb()->IsPassFb(TUITU_FB_TYPE_NORMAL, chapter_cfg->param_a, chapter_cfg->param_b) ? 1 : 0;
			}
			break;

			//case CONDITION_TYPE_TUITU_FB_HARD:
			//{
			//	chapter_param = m_role->GetTuituFb()->IsPassFb(TUITU_FB_TYPE_HARD, chapter_cfg->param_a, chapter_cfg->param_b) ? 1 : 0;
			//}
			//break;

			case CONDITION_TYPE_GUILD_TASK:
			{
				chapter_param = m_param.finish_guild_task_times;
			}
			break;

			case CONDITION_TYPE_DAILY_TASK:
			{
				chapter_param = m_param.finish_daily_task_times;
			}
			break;

			case CONDITION_TYPE_WABAO:
			{
				chapter_param = m_param.wabao_times;
			}
			break;

			case CONDITION_TYPE_OPEN_GUILD_BOX:
			{
				chapter_param = m_param.open_guild_box_times;
			}
			break;

			case CONDITION_TYPE_HOTSPRING_JOIN:
			{
				chapter_param = m_param.hotspring_join_times;
			}
			break;

			case CONDITION_TYPE_HOTSPRING_ANSWER_RIGHT:
			{
				chapter_param = m_param.hotspring_answer_right_times;
			}
			break;

			case CONDITION_TYPE_MILLIONAIRE_BOX:
			{
				chapter_param = m_param.millionaire_box_times;
			}
			break;

			case CONDITION_TYPE_HUSONG:
			{
				chapter_param = m_param.husong_times;
			}
			break;

			case CONDITION_TYPE_ENTER_EXP_FB:
			{
				chapter_param = m_param.enter_exp_fb_times;
			}
			break;

			case CONDITION_TYPE_PASS_PHASE_FB:
			{
				chapter_param = m_param.pass_phase_fb_times;
			}
			break;

			case CONDITION_TYPE_WANGLING_TASK:
			{
				chapter_param = m_param.wangling_task_times;
			}
			break;

			case CONDITION_TYPE_TIANJIANGCAIBAO_TASK:
			{
				chapter_param = m_param.tianjiangcaibao_task_times;
			}
			break;

			case CONDITION_TYPE_SHUIJING_TASK:
			{
				chapter_param = m_param.shuijing_task_times;
			}
			break;

			case CONDITION_TYPE_SHUIJING_GATHER:
			{
				chapter_param = m_param.shuijing_gather_times;
			}
			break;

			case CONDITION_TYPE_KILL_MIKU_BOSS:
			{
				chapter_param = m_param.kill_miku_boss;
			}
			break;

			case CONDITION_TYPE_KILL_WORLD_BOSS:
			{
				chapter_param = m_param.kill_world_boss;
			}
			break;

			case CONDITION_TYPE_KILL_ACTIVE_BOSS:
			{
				chapter_param = m_param.kill_active_boss;
			}
			break;

			case CONDITION_TYPE_KILL_DABAO_BOSS:
			{
				chapter_param = m_param.kill_dabao_boss;
			}
			break;

			case CONDITION_TYPE_KILL_ROLE_IN_FIGHTING:
			{
				chapter_param = m_param.kill_other_role_in_fighting;
			}
			break;

			case CONDITION_TYPE_MINE_TIMES:
			{
				chapter_param = m_param.mine_times;
			}
			break;

			case CONDITION_TYPE_FISH_NUM:
			{
				chapter_param = m_param.fish_num;
			}
			break;

			case CONDITION_TYPE_SAILING_NUM:
			{
				chapter_param = m_param.sailing_num;
			}
			break;

			case CONDITION_TYPE_ONLINE_TIME:
			{
				chapter_param = m_role->GetOnlineTime() / 3600;
			}
			break;

			case CONDITION_TYPE_KILL_THREE_TYPE_BOSS:
			{
				chapter_param = m_param.kill_miku_boss + m_param.kill_world_boss + m_param.kill_active_boss;
			}
			break;

			case CONDITION_TYPE_KILL_MONSTER_NUM:
			{
				chapter_param = m_param.kill_monster_num;
			}
			break;

			case CONDITION_TYPE_ACTIVE_DEGREE:
			{
				chapter_param = m_param.active_degree;
			}
			break;

			case ZHUANGBEI_CONDITION_TYPE:
			{
				chapter_param = m_role->GetEquipmentManager()->IsSatisfyMagicalPrecious(chapter_cfg->param_a, chapter_cfg->param_b, chapter_cfg->param_c) ? 1 : 0;
			}
			break;

			case STONE_CONDITION_TYPE:
			{
				chapter_param = m_role->GetStoneManager()->IsSatisfyMagicalPrecious(chapter_cfg->param_a, chapter_cfg->param_b) ? 1 : 0;
			}
			break;

			case DUANZAO_CONDITION_TYPE:
			{
				chapter_param = m_role->GetEquipSuit()->IsSatisfyMagicalPrecious(chapter_cfg->param_a, chapter_cfg->param_b) ? 1 : 0;
			}
			break;

			case CONDITION_TYPE_WEAR_EQUIPMENT:
			{
				chapter_param = m_role->GetEquipmentManager()->GetSatisfyMagicalPrecious2Count(chapter_cfg->param_b, chapter_cfg->param_c);
			}
			break;

			case CONDITION_TYPE_COLLECT_CARD:
			{
				chapter_param = m_role->GetCard()->GetSatisfyMagicalPreciousCount(chapter_cfg->param_b);
			}
			break;

			case CONDITION_TYPE_XIANYUAN_EQUIP_LEVEL:
			{
				chapter_param = m_role->GetShenZhuang()->GetTotalLevel();
			}
			break;

			case CONDITION_TYPE_WEAR_MARRY_EQUIPMENT:
			{
				GlobalRole *g_role = GlobalRoleManager::Instance().GetGlobalRole(m_role->GetUID());
				if (nullptr != g_role)
				{
					chapter_param = g_role->GetQingyuanGlobal()->GetSatisfyMagicalPreciousEquipCount(chapter_cfg->param_b, chapter_cfg->param_c);
				}
				else
				{
					chapter_param = 0;
				}
			}
			break;

			case CONDITION_TYPE_COLLECT_JINGLING:
			{
				chapter_param = m_role->GetJingLingMgr()->GetPutOnJinglingCount();
			}
			break;

			case CONDITION_TYPE_WEAR_LEFT_GOUYU_ORDER:
			{
				chapter_param = m_role->GetEquipmentManager()->GetEquipOrder(Equipment::E_INDEX_GOUYU_LEFT);
			}
			break;

			case CONDITION_TYPE_WEAR_RIGHT_GOUYU_ORDER:
			{
				chapter_param = m_role->GetEquipmentManager()->GetEquipOrder(Equipment::E_INDEX_GOUYU_RIGHT);
			}
			break;

			case CONDITION_TYPE_PRECIOUS_BOSS_SCORE:
			{
				chapter_param = m_param.history_precious_boss_score;
			}
			break;

			case CONDITION_TYPE_ACTIVE_SHENGZHOU_WEAPON:
			{
				chapter_param = m_role->GetShenzhouWeapon()->GetActiveCount();
			}
			break;

			case CONDITION_TYPE_XIANNV_GONGMING_LEVEL:
			{
				chapter_param = m_role->GetXiannvManager()->GetGongMingTotalLevel();
			}
			break;

			case CONDITION_TYPE_XIANNV_SHENGWU_LEVEL:
			{
				chapter_param = m_role->GetXiannvManager()->GetShengwuTotalLevel();
			}
			break;

			case CONDITION_TYPE_LIEMING_COUNT:
			{
				chapter_param = m_role->GetLieMingMgr()->GetSatisfyMagicalPreciousCount(chapter_cfg->param_b);
			}
			break;

			case CONDITION_TYPE_SHENGE_COUNT:
			{
				chapter_param = m_role->GetShengeSystem()->GetSatisfyMagicalPreciousCount(chapter_cfg->param_b);
			}
			break;

			case CONDITION_TYPE_SHENGZHOU_WEAPON_HUNYIN:
			{
				chapter_param = m_role->GetShenzhouWeapon()->GetSatisfyMagicalPreciousHunyinCount(chapter_cfg->param_b);
			}
			break;

			case CONDITION_TYPE_SHENSHOU_COUNT:
			{
				chapter_param = m_role->GetShenshou()->GetActiveCount();
			}
			break;

			case CONDITION_TYPE_CHINESE_ZODIAC_LEVEL:
			{
				chapter_param = m_role->GetChineseZodiac()->GetTotalLevel();
			}
			break;

			case CONDITION_TYPE_ACTIVE_GREATE_SOLDIER:
			{
				chapter_param = m_role->GetGreateSoldier()->GetActiveGreateSoldierCount();
			}
			break;

			default:
				break;
			}
		}
	}

	int send_len = sizeof(Protocol::SCSendMagicalPreciousAllInfo) -
		sizeof(Protocol::SCSendMagicalPreciousAllInfo::ChapterParam) * 
		(MAGICAL_PRECIOUS_CHAPTER_COUNT * MAGICAL_PRECIOUS_CHAPTER_COUNT * MAGICAL_PRECIOUS_CHAPTER_FLAG_COUNT - cmd.param_list_len);

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cmd, send_len);
}

void MagicalPrecious::SendMagicalPreciousChapterInfo(int chapter)
{
	Protocol::SCSendMagicalPreciousCurChapterInfo cmd;
	cmd.fetch_chapter = chapter;
	for (int j = 0; j < MAGICAL_PRECIOUS_CHAPTER_FLAG_COUNT; j++)
	{
		cmd.chapter_fetch_reward_flag[j] = m_param.chapter_fetch_reward_flag[chapter][j];
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cmd, sizeof(cmd));
}

void MagicalPrecious::SendMagicalPreciousConditionChange(int condition_type)
{
	// 完成了就不发信息了
	if (m_param.current_chapter == FINISH_CHAPTER_ID)
	{
		return;
	}

	Protocol::SCMagicalPreciousConditionParamChange cmd;

	const std::vector<const MagicalPreciousChapterCfg *> &cfg_vec = LOGIC_CONFIG->GetMagicalPreciousCfg().GetChapterCfgByCondition(condition_type);
	
	cmd.param_list_len = 0;
	for (auto chapter_cfg : cfg_vec)
	{
		if (nullptr == chapter_cfg)
		{
			continue;
		}

		int chapter_param = 0;
		switch (condition_type)
		{
		case CONDITION_TYPE_TOTAL_GONGJI:
		{
			chapter_param = m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI);
		}
		break;

		case CONDITION_TYPE_TOTAL_FANGYU:
		{
			chapter_param = m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU);
		}
		break;

		case CONDITION_TYPE_TOTAL_MAXHP:
		{
			chapter_param = m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP);
		}
		break;

		case CONDITION_TYPE_TOTAL_SHANBI:
		{
			chapter_param = m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI);
		}
		break;

		case CONDITION_TYPE_TOTAL_MINGZHONG:
		{
			chapter_param = m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG);
		}
		break;

		case CONDITION_TYPE_TOTAL_BAOJI:
		{
			chapter_param = m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI);
		}
		break;

		case CONDITION_TYPE_TOTAL_JIANREN:
		{
			chapter_param = m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN);
		}
		break;

		case CONDITION_TYPE_MOUNT_GRADE:
		{
			chapter_param = m_role->GetMountManager()->GetMountParam()->grade;
		}
		break;

		case CONDITION_TYPE_WING_GRADE:
		{
			chapter_param = m_role->GetWing()->GetWingParam()->grade;
		}
		break;

		case CONDITION_TYPE_HALO_GRADE:
		{
			chapter_param = m_role->GetHalo()->GetHaloParam()->grade;
		}
		break;

		case CONDITION_TYPE_SHENGONG_GRADE:
		{
			chapter_param = m_role->GetShengong()->GetShengongParam()->grade;
		}
		break;

		case CONDITION_TYPE_SHENYI_GRADE:
		{
			chapter_param = m_role->GetShenyi()->GetShenyiParam()->grade;
		}
		break;

		case CONDITION_TYPE_FIGHT_MOUNT_GRADE:
		{
			chapter_param = m_role->GetFightMountManager()->GetFightMountParam()->grade;
		}
		break;

		case CONDITION_TYPE_MOUNT_STAR:
		{
			chapter_param = m_role->GetMountManager()->GetMountParam()->star_level >= chapter_cfg->param_a ? 1 : 0;
		}
		break;

		case CONDITION_TYPE_WING_STAR:
		{
			chapter_param = m_role->GetWing()->GetWingParam()->star_level >= chapter_cfg->param_a ? 1 : 0;
		}
		break;

		case CONDITION_TYPE_HALO_STAR:
		{
			chapter_param = m_role->GetHalo()->GetHaloParam()->star_level >= chapter_cfg->param_a ? 1 : 0;
		}
		break;

		case CONDITION_TYPE_SHENGONG_STAR:
		{
			chapter_param = m_role->GetShengong()->GetShengongParam()->star_level >= chapter_cfg->param_a ? 1 : 0;
		}
		break;

		case CONDITION_TYPE_SHENYI_STAR:
		{
			chapter_param = m_role->GetShenyi()->GetShenyiParam()->star_level >= chapter_cfg->param_a ? 1 : 0;
		}
		break;

		case CONDITION_TYPE_FIGHT_MOUNT_STAR:
		{
			chapter_param = m_role->GetFightMountManager()->GetFightMountParam()->star_level >= chapter_cfg->param_a ? 1 : 0;
		}
		break;

		case CONDITION_TYPE_FOOTPRINT_GRADE:
		{
			chapter_param = m_role->GetFootPrint()->GetFootprintParam()->grade;
		}
		break;

		case CONDITION_TYPE_ALL_CAPACITY:
		{
			chapter_param = m_role->GetCapability()->GetTotalCapability();
		}
		break;

		case CONDITION_TYPE_RUNESYSTER_CAPACITY:
		{
			chapter_param = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_RUNE_SYSTEM);
		}
		break;

		case CONDITION_TYPE_SHENGE_CAPACITY:
		{
			chapter_param = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_SHENGE_SYSTEM);
		}
		break;

		case CONDITION_TYPE_SHENZHOU_WEAPON_CAPACITY:
		{
			chapter_param = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_SHENZHOU_WEAPON);
		}
		break;

		case CONDITION_TYPE_CHINESE_ZODIAC_CAPACITY:
		{
			chapter_param = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_CHINESE_ZODIAC);
		}
		break;

		case CONDITION_TYPE_JINGLING_CAPACITY:
		{
			chapter_param = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_JINGLING);
		}
		break;

		case CONDITION_TYPE_JINGLING_CHENGZHANG:
		{
			chapter_param = m_role->GetJingLingMgr()->GetHistoryMaxChengzhang();
		}
		break;

		case CONDITION_TYPE_JINGLING_WUXING:
		{
			chapter_param = m_role->GetJingLingMgr()->GetHistoryMaxWuxing();
		}
		break;

		case CONDITION_TYPE_EQUIP_STRENGTHEN:
		{
			chapter_param = m_role->GetEquipmentManager()->GetTotalStrengthen();
		}
		break;

		case CONDITION_TYPE_EQUIP_STAR:
		{
			chapter_param = m_role->GetEquipmentManager()->GetTotalStarLevel();
		}
		break;

		case CONDITION_TYPE_EQUIP_STONE:
		{
			chapter_param = m_role->GetStoneManager()->GetTotalStoneLevel();
		}
		break;

		case CONDITION_TYPE_ROLE_LEVEL:
		{
			chapter_param = m_role->GetLevel();
		}
		break;

		case CONDITION_TYPE_XIANNV_ZIZHI_LEVEL:
		{
			chapter_param = m_role->GetXiannvManager()->GetMaxXiannvZizhi();
		}
		break;

		case CONDITION_TYPE_RUNETOWER_LEVEL:
		{
			chapter_param = m_role->GetRuneSystem()->GetRuneTowerPassLayer();
		}
		break;

		case CONDITION_TYPE_PATA_FB_LEVEL:
		{
			chapter_param = m_role->GetRolePataFB()->GetPassLevel();
		}
		break;

		case CONDITION_TYPE_TUITU_FB_NORMAL:
		{
			chapter_param = m_role->GetTuituFb()->IsPassFb(TUITU_FB_TYPE_NORMAL, chapter_cfg->param_a, chapter_cfg->param_b) ? 1 : 0;
		}
		break;

		//case CONDITION_TYPE_TUITU_FB_HARD:
		//{
		//	chapter_param = m_role->GetTuituFb()->IsPassFb(TUITU_FB_TYPE_HARD, chapter_cfg->param_a, chapter_cfg->param_b) ? 1 : 0;
		//}
		//break;

		case CONDITION_TYPE_GUILD_TASK:
		{
			chapter_param = m_param.finish_guild_task_times;
		}
		break;

		case CONDITION_TYPE_DAILY_TASK:
		{
			chapter_param = m_param.finish_daily_task_times;
		}
		break;

		case CONDITION_TYPE_WABAO:
		{
			chapter_param = m_param.wabao_times;
		}
		break;

		case CONDITION_TYPE_OPEN_GUILD_BOX:
		{
			chapter_param = m_param.open_guild_box_times;
		}
		break;

		case CONDITION_TYPE_HOTSPRING_JOIN:
		{
			chapter_param = m_param.hotspring_join_times;
		}
		break;

		case CONDITION_TYPE_HOTSPRING_ANSWER_RIGHT:
		{
			chapter_param = m_param.hotspring_answer_right_times;
		}
		break;

		case CONDITION_TYPE_MILLIONAIRE_BOX:
		{
			chapter_param = m_param.millionaire_box_times;
		}
		break;

		case CONDITION_TYPE_HUSONG:
		{
			chapter_param = m_param.husong_times;
		}
		break;

		case CONDITION_TYPE_ENTER_EXP_FB:
		{
			chapter_param = m_param.enter_exp_fb_times;
		}
		break;

		case CONDITION_TYPE_PASS_PHASE_FB:
		{
			chapter_param = m_param.pass_phase_fb_times;
		}
		break;

		case CONDITION_TYPE_WANGLING_TASK:
		{
			chapter_param = m_param.wangling_task_times;
		}
		break;

		case CONDITION_TYPE_TIANJIANGCAIBAO_TASK:
		{
			chapter_param = m_param.tianjiangcaibao_task_times;
		}
		break;

		case CONDITION_TYPE_SHUIJING_TASK:
		{
			chapter_param = m_param.shuijing_task_times;
		}
		break;

		case CONDITION_TYPE_SHUIJING_GATHER:
		{
			chapter_param = m_param.shuijing_gather_times;
		}
		break;

		case CONDITION_TYPE_KILL_MIKU_BOSS:
		{
			chapter_param = m_param.kill_miku_boss;
		}
		break;

		case CONDITION_TYPE_KILL_WORLD_BOSS:
		{
			chapter_param = m_param.kill_world_boss;
		}
		break;

		case CONDITION_TYPE_KILL_ACTIVE_BOSS:
		{
			chapter_param = m_param.kill_active_boss;
		}
		break;

		case CONDITION_TYPE_KILL_DABAO_BOSS:
		{
			chapter_param = m_param.kill_dabao_boss;
		}
		break;

		case CONDITION_TYPE_KILL_ROLE_IN_FIGHTING:
		{
			chapter_param = m_param.kill_other_role_in_fighting;
		}
		break;

		case CONDITION_TYPE_MINE_TIMES:
		{
			chapter_param = m_param.mine_times;
		}
		break;

		case CONDITION_TYPE_FISH_NUM:
		{
			chapter_param = m_param.fish_num;
		}
		break;

		case CONDITION_TYPE_SAILING_NUM:
		{
			chapter_param = m_param.sailing_num;
		}
		break;

		case CONDITION_TYPE_ONLINE_TIME:
		{
			chapter_param = m_role->GetOnlineTime() / 3600;
		}
		break;

		case CONDITION_TYPE_KILL_THREE_TYPE_BOSS:
		{
			chapter_param = m_param.kill_miku_boss + m_param.kill_world_boss + m_param.kill_active_boss;
		}
		break;

		case CONDITION_TYPE_KILL_MONSTER_NUM:
		{
			chapter_param = m_param.kill_monster_num;
		}
		break;

		case CONDITION_TYPE_ACTIVE_DEGREE:
		{
			chapter_param = m_param.active_degree;
		}
		break;

		case ZHUANGBEI_CONDITION_TYPE:
		{
			chapter_param = m_role->GetEquipmentManager()->IsSatisfyMagicalPrecious(chapter_cfg->param_a, chapter_cfg->param_b, chapter_cfg->param_c) ? 1 : 0;
		}
		break;

		case STONE_CONDITION_TYPE:
		{
			chapter_param = m_role->GetStoneManager()->IsSatisfyMagicalPrecious(chapter_cfg->param_a, chapter_cfg->param_b) ? 1 : 0;
		}
		break;

		case DUANZAO_CONDITION_TYPE:
		{
			chapter_param = m_role->GetEquipSuit()->IsSatisfyMagicalPrecious(chapter_cfg->param_a, chapter_cfg->param_b) ? 1 : 0;
		}
		break;

		case CONDITION_TYPE_WEAR_EQUIPMENT:
		{
			chapter_param = m_role->GetEquipmentManager()->GetSatisfyMagicalPrecious2Count(chapter_cfg->param_b, chapter_cfg->param_c);
		}
		break;

		case CONDITION_TYPE_COLLECT_CARD:
		{
			chapter_param = m_role->GetCard()->GetSatisfyMagicalPreciousCount(chapter_cfg->param_b);
		}
		break;

		case CONDITION_TYPE_XIANYUAN_EQUIP_LEVEL:
		{
			chapter_param = m_role->GetShenZhuang()->GetTotalLevel();
		}
		break;

		case CONDITION_TYPE_WEAR_MARRY_EQUIPMENT:
		{
			GlobalRole *g_role = GlobalRoleManager::Instance().GetGlobalRole(m_role->GetUID());
			if (nullptr != g_role)
			{
				chapter_param = g_role->GetQingyuanGlobal()->GetSatisfyMagicalPreciousEquipCount(chapter_cfg->param_b, chapter_cfg->param_c);
			}
			else
			{
				chapter_param = 0;
			}
		}
		break;

		case CONDITION_TYPE_COLLECT_JINGLING:
		{
			chapter_param = m_role->GetJingLingMgr()->GetPutOnJinglingCount();
		}
		break;

		case CONDITION_TYPE_WEAR_LEFT_GOUYU_ORDER:
		{
			chapter_param = m_role->GetEquipmentManager()->GetEquipOrder(Equipment::E_INDEX_GOUYU_LEFT);
		}
		break;

		case CONDITION_TYPE_WEAR_RIGHT_GOUYU_ORDER:
		{
			chapter_param = m_role->GetEquipmentManager()->GetEquipOrder(Equipment::E_INDEX_GOUYU_RIGHT);
		}
		break;

		case CONDITION_TYPE_PRECIOUS_BOSS_SCORE:
		{
			chapter_param = m_param.history_precious_boss_score;
		}
		break;

		case CONDITION_TYPE_ACTIVE_SHENGZHOU_WEAPON:
		{
			chapter_param = m_role->GetShenzhouWeapon()->GetActiveCount();
		}
		break;

		case CONDITION_TYPE_XIANNV_GONGMING_LEVEL:
		{
			chapter_param = m_role->GetXiannvManager()->GetGongMingTotalLevel();
		}
		break;

		case CONDITION_TYPE_XIANNV_SHENGWU_LEVEL:
		{
			chapter_param = m_role->GetXiannvManager()->GetShengwuTotalLevel();
		}
		break;

		case CONDITION_TYPE_LIEMING_COUNT:
		{
			chapter_param = m_role->GetLieMingMgr()->GetSatisfyMagicalPreciousCount(chapter_cfg->param_b);
		}
		break;

		case CONDITION_TYPE_SHENGE_COUNT:
		{
			chapter_param = m_role->GetShengeSystem()->GetSatisfyMagicalPreciousCount(chapter_cfg->param_b);
		}
		break;

		case CONDITION_TYPE_SHENGZHOU_WEAPON_HUNYIN:
		{
			chapter_param = m_role->GetShenzhouWeapon()->GetSatisfyMagicalPreciousHunyinCount(chapter_cfg->param_b);
		}
		break;

		case CONDITION_TYPE_SHENSHOU_COUNT:
		{
			chapter_param = m_role->GetShenshou()->GetActiveCount();
		}
		break;

		case CONDITION_TYPE_CHINESE_ZODIAC_LEVEL:
		{
			chapter_param = m_role->GetChineseZodiac()->GetTotalLevel();
		}
		break;

		case CONDITION_TYPE_ACTIVE_GREATE_SOLDIER:
		{
			chapter_param = m_role->GetGreateSoldier()->GetActiveGreateSoldierCount();
		}
		break;

		default:
			break;
		}
		
		cmd.param_list[cmd.param_list_len++] = Protocol::SCSendMagicalPreciousAllInfo::ChapterParam(chapter_cfg->chapter_id, chapter_cfg->reward_index, chapter_param);
	}

	int send_len = sizeof(cmd) - sizeof(Protocol::SCSendMagicalPreciousAllInfo::ChapterParam) * (MAGICAL_PRECIOUS_CHAPTER_COUNT - cmd.param_list_len);
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cmd, send_len);
}

void MagicalPrecious::AddConditionTimes(int condition_type, int add_times)
{
	switch (condition_type)
	{
	case CONDITION_TYPE_GUILD_TASK:
	{
		m_param.finish_daily_task_times += add_times;
	}
	break;

	case CONDITION_TYPE_DAILY_TASK:
	{
		m_param.finish_guild_task_times += add_times;
	}
	break;

	case CONDITION_TYPE_WABAO:
	{
		m_param.wabao_times += add_times;
	}
	break;

	case CONDITION_TYPE_OPEN_GUILD_BOX:
	{
		m_param.open_guild_box_times += add_times;
	}
	break;

	case CONDITION_TYPE_HOTSPRING_JOIN:
	{
		m_param.hotspring_join_times += add_times;
	}
	break;

	case CONDITION_TYPE_HOTSPRING_ANSWER_RIGHT:
	{
		m_param.hotspring_answer_right_times += add_times;
	}
	break;

	case CONDITION_TYPE_MILLIONAIRE_BOX:
	{
		m_param.millionaire_box_times += add_times;
	}
	break;

	case CONDITION_TYPE_HUSONG:
	{
		m_param.husong_times += add_times;
	}
	break;

	case CONDITION_TYPE_ENTER_EXP_FB:
	{
		m_param.enter_exp_fb_times += add_times;
	}
	break;

	case CONDITION_TYPE_PASS_PHASE_FB:
	{
		m_param.pass_phase_fb_times += add_times;
	}
	break;

	case CONDITION_TYPE_WANGLING_TASK:
	{
		m_param.wangling_task_times += add_times;
	}
	break;

	case CONDITION_TYPE_TIANJIANGCAIBAO_TASK:
	{
		m_param.tianjiangcaibao_task_times += add_times;
	}
	break;

	case CONDITION_TYPE_SHUIJING_TASK:
	{
		m_param.shuijing_task_times += add_times;
	}
	break;

	case CONDITION_TYPE_SHUIJING_GATHER:
	{
		m_param.shuijing_gather_times += add_times;
	}
	break;

	case CONDITION_TYPE_KILL_MIKU_BOSS:
	{
		m_param.kill_miku_boss += add_times;
	}
	break;

	case CONDITION_TYPE_KILL_WORLD_BOSS:
	{
		m_param.kill_world_boss += add_times;
	}
	break;

	case CONDITION_TYPE_KILL_ACTIVE_BOSS:
	{
		m_param.kill_active_boss += add_times;
	}
	break;

	case CONDITION_TYPE_KILL_DABAO_BOSS:
	{
		m_param.kill_dabao_boss += add_times;
	}
	break;

	case CONDITION_TYPE_KILL_ROLE_IN_FIGHTING:
	{
		m_param.kill_other_role_in_fighting += add_times;
	}
	break;

	case CONDITION_TYPE_MINE_TIMES:
	{
		m_param.mine_times += add_times;
	}
	break;

	case CONDITION_TYPE_FISH_NUM:
	{
		m_param.fish_num += add_times;
	}
	break;

	case CONDITION_TYPE_SAILING_NUM:
	{
		m_param.sailing_num += add_times;
	}
	break;

	case CONDITION_TYPE_KILL_MONSTER_NUM:
	{
		m_param.kill_monster_num += add_times;
	}
	break;

	case CONDITION_TYPE_ACTIVE_DEGREE:
	{
		m_param.active_degree += add_times;
	}
	break;

	case CONDITION_TYPE_PRECIOUS_BOSS_SCORE:
	{
		m_param.history_precious_boss_score += add_times;
	}
	break;

	default:
		break;
	}

	this->SendMagicalPreciousConditionChange(condition_type);
}

