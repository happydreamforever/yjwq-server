#include "upgradecardbuy.hpp"
#include "upgradecardbuyconfig.hpp"
#include "gamecommon.h"
#include "protocal/msgother.h"
#include "config/logicconfigmanager.hpp"
#include "global/randactivity/randactivitymanager.hpp"
#include "servercommon/errornum.h"
#include "config/sharedconfig/sharedconfig.h"
#include "other/mount/mountmanager.hpp"
#include "other/wing/wingmanager.hpp"
#include "other/halo/halomanager.hpp"
#include "other/footprint/footprint.hpp"
#include "other/fightmount/fightmountmanager.hpp"
#include "other/shengong/shengongmanager.hpp"
#include "other/shenyi/shenyimanager.hpp"
#include "other/yaoshi/yaoshimanager.hpp"
#include "other/toushi/toushimanager.hpp"
#include "other/qilinbi/qilinbimanager.hpp"
#include "other/mask/maskmanager.hpp"
#include "other/xianbao/xianbaomanager.hpp"
#include "other/lingzhu/lingzhumanager.hpp"
#include "other/lingchong/lingchongmanager.hpp"
#include "other/linggong/linggongmanager.hpp"
#include "other/lingqi/lingqimanager.hpp"
#include "item/knapsack.h"

std::map<int, int> UpgradeCardBuy::m_activity_bitflag_related_map =
{
	{ RAND_ACTIVITY_TYPE_MOUNT_UPGRADE, 0 },			// 坐骑进阶
	{ RAND_ACTIVITY_TYPE_WING_UPGRADE, 1 },				// 羽翼进阶
	{ RAND_ACTIVITY_TYPE_HALO_UPGRADE_NEW, 2 },			// 光环进阶
	{ RAND_ACTIVITY_TYPE_FOOTPRINT_UPGRADE_NEW, 3 },	// 足迹进阶
	{ RAND_ACTIVITY_TYPE_FIGHTMOUNT_UPGRADE_NEW, 4 },	// 战斗坐骑进阶
	{ RAND_ACTIVITY_TYPE_SHENGONG_UPGRADE_NEW, 5 },		// 伙伴光环
	{ RAND_ACTIVITY_TYPE_SHENYI_UPGRADE_NEW, 6 },		// 伙伴法阵
	{ RAND_ACTIVITY_TYPE_YAOSHI_UPGRADE, 7 },			// 腰饰
	{ RAND_ACTIVITY_TYPE_TOUSHI_UPGRADE, 8 },			// 头饰
	{ RAND_ACTIVITY_TYPE_QILINBI_UPGRADE, 9 },			// 麒麟臂
	{ RAND_ACTIVITY_TYPE_MASK_UPGRADE, 10 },			// 面具
	{ RAND_ACTIVITY_TYPE_XIANBAO_UPGRADE, 11 },			// 仙宝
	{ RAND_ACTIVITY_TYPE_LINGZHU_UPGRADE, 12 },			// 灵珠
	{ RAND_ACTIVITY_TYPE_LINGCHONG_UPGRADE, 13},		// 灵宠
	{ RAND_ACTIVITY_TYPE_LINGGONG_UPGRADE, 14},			// 灵弓
	{ RAND_ACTIVITY_TYPE_LINGQI_UPGRADE, 15},			// 灵骑
};

int UpgradeCardBuy::GetIndexByActiityID(int activity_id)
{
	auto it = m_activity_bitflag_related_map.find(activity_id);
	if (m_activity_bitflag_related_map.end() != it)
	{
		return it->second;
	}

	return -1;
}

int UpgradeCardBuy::GetGrade(int activity_id)
{
	int grade = -1;
	switch (activity_id)
	{
		case RAND_ACTIVITY_TYPE_MOUNT_UPGRADE:
			{
				grade = m_role->GetMountManager()->GetMountParam()->grade;
			}
			break;

		case RAND_ACTIVITY_TYPE_WING_UPGRADE:
			{
				grade = m_role->GetWing()->GetWingParam()->grade;
			}
			break;

		case RAND_ACTIVITY_TYPE_HALO_UPGRADE_NEW:
			{
				grade = m_role->GetHalo()->GetHaloParam()->grade;
			}
			break;

		case RAND_ACTIVITY_TYPE_FOOTPRINT_UPGRADE_NEW:
			{
				grade = m_role->GetFootPrint()->GetFootprintParam()->grade;
			}
			break;

		case RAND_ACTIVITY_TYPE_FIGHTMOUNT_UPGRADE_NEW:
			{
				grade = m_role->GetFightMountManager()->GetFightMountParam()->grade;
			}
			break;

		case RAND_ACTIVITY_TYPE_SHENGONG_UPGRADE_NEW:
			{
				grade = m_role->GetShengong()->GetShengongParam()->grade;
			}
			break;

		case RAND_ACTIVITY_TYPE_SHENYI_UPGRADE_NEW:
			{
				grade = m_role->GetShenyi()->GetShenyiParam()->grade;
			}
			break;

		case RAND_ACTIVITY_TYPE_YAOSHI_UPGRADE:
			{
				grade = m_role->GetYaoShiManager()->GetYaoShiParam()->grade;
			}
			break;

		case RAND_ACTIVITY_TYPE_TOUSHI_UPGRADE:
			{
				grade = m_role->GetTouShiManager()->GetTouShiParam()->grade;
			}
			break;

		case RAND_ACTIVITY_TYPE_QILINBI_UPGRADE:
			{
				grade = m_role->GetQiLinBiManager()->GetQiLinBiParam()->grade;
			}
			break;

		case RAND_ACTIVITY_TYPE_MASK_UPGRADE:
			{
				grade = m_role->GetMaskManager()->GetMaskParam()->grade;
			}
			break;

		case RAND_ACTIVITY_TYPE_XIANBAO_UPGRADE:
			{
				grade = m_role->GetXianBaoManager()->GetXianBaoParam()->grade;
			}
			break;

		case RAND_ACTIVITY_TYPE_LINGZHU_UPGRADE:
			{
				grade = m_role->GetLingZhuManager()->GetLingZhuParam()->grade;
			}
			break;

		case RAND_ACTIVITY_TYPE_LINGCHONG_UPGRADE:
			{
				grade = m_role->GetLingChongManager()->GetParam()->grade;
			}
			break;

		case RAND_ACTIVITY_TYPE_LINGGONG_UPGRADE:
			{
				grade = m_role->GetLingGongManager()->GetLingGongParam()->grade;
			}
			break;

		case RAND_ACTIVITY_TYPE_LINGQI_UPGRADE:
			{
				grade = m_role->GetLingQiManager()->GetLingQiParam()->grade;
			}
			break;

		default:
			break;
	}

	return grade;
}

void UpgradeCardBuy::OnRoleLogin()
{
	time_t now_second = EngineAdapter::Instance().Time();

	if (m_param.last_reset_time == 0 || GetDayIndex(m_param.last_reset_time, now_second) != 0)
	{
		this->UpdateTodayGrade();
		m_param.last_reset_time = now_second;
	}

	this->SendAllInfo();
}

void UpgradeCardBuy::OnDayChange(UInt32 old_dayid, UInt32 now_dayid)
{
	m_param.upgrade_card_buy_flag = 0;
	this->UpdateTodayGrade();
	m_param.last_reset_time = EngineAdapter::Instance().Time();

	this->SendAllInfo();
}

void UpgradeCardBuy::UpdateTodayGrade()
{
	for (auto &it : m_activity_bitflag_related_map)
	{
		short grade = this->GetGrade(it.first);
		m_param.today_upgrade_system_grade[it.second] = grade;
	}
}

void UpgradeCardBuy::SendAllInfo()
{
	for (auto &it : m_activity_bitflag_related_map)
	{
		this->SendUpgradeCardBuyInfo(it.first);
	}
}

void UpgradeCardBuy::SendUpgradeCardBuyInfo(int activity_id)
{
	static Protocol::SCUpgradeCardBuyInfo msg;

	msg.activity_id = activity_id;

	int index = UpgradeCardBuy::GetIndexByActiityID(activity_id);

	msg.grade = m_param.today_upgrade_system_grade[index];
	msg.is_already_buy = IS_BIT_SET(m_param.upgrade_card_buy_flag, index);

	SEND_TO_ROLE(m_role, msg);
}

void UpgradeCardBuy::OnUpgradeCardBuyReq(int activity_id, ItemID item_id)
{
	// 活动未开启
	if (!RandActivityManager::Instance().IsRandActivityOpen(activity_id))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	// 已经购买过
	int index = UpgradeCardBuy::GetIndexByActiityID(activity_id);
	if (IS_BIT_SET(m_param.upgrade_card_buy_flag, index))
	{
		m_role->NoticeNum(errornum::EN_UPGRADE_CARD_BUY_ALREADY_BUY);
		return;
	}

	short opengame_day = SHAREDCONFIG->GetOpenServerConfig().GetOpenServerDayIndex() + 1;

	// 前X天不让购买
	short limit_opengame_day = UPGRADE_CARD_BUY_CFG().GetOpengameDayLimit();
	if (opengame_day <= limit_opengame_day)
	{
		return;
	}

	UpgradeCardInfo *cfg = UPGRADE_CARD_BUY_CFG().GetUpgradeCardInfo(activity_id, opengame_day, m_param.today_upgrade_system_grade[index]);
	if (nullptr == cfg)
	{
		m_role->NoticeNum(errornum::EN_CONFIG_ERROR);
		return;
	}

	// 请求购买的是否一样
	if (item_id != cfg->item_id)
	{
		m_role->NoticeNum(errornum::EN_ILLEGAL_OPERA);
		return;
	}

	// 背包空格
	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	// 检查消耗
	if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(cfg->need_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}
	m_role->GetKnapsack()->GetMoney()->UseGold(cfg->need_gold, __FUNCTION__);

	// 给道具
	ItemConfigData card_item(cfg->item_id, true, 1);
	m_role->GetKnapsack()->Put(card_item, PUT_REASON_UPGRADE_CARD_BUY);

	SET_BIT(m_param.upgrade_card_buy_flag, index);
	this->SendUpgradeCardBuyInfo(activity_id);
}
