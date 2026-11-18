#include "rolepatafbnew.hpp"
#include "engineadapter.h"
#include "protocal/msgother.h"
#include "obj/character/role.h"
#include "config/logicconfigmanager.hpp"
#include "other/fb/patafbnewconfig.hpp"
#include "scene/scene.h"
#include "servercommon/errornum.h"
#include "protocal/msgfb.h"
#include "global/usercache/usercache.hpp"
#include "other/event/eventhandler.hpp"
#include "item/knapsack.h"
#include "other/daycounter/daycounter.hpp"
#include "other/achieve/title/titlemanager.hpp"
#include "other/mojie/mojieskill.hpp"
#include "other/capability/capability.hpp"
#include "servercommon/noticenum.h"

RolePataFBNew::RolePataFBNew() 
	: m_role(NULL), m_pass_level(0), m_today_level(0), m_pata_shenqi_level(0), 
	m_next_flush_exp_timestamp(0), m_shenqi_store_exp(0)
{
}

RolePataFBNew::~RolePataFBNew()
{
}

void RolePataFBNew::Init(Role *role, short pass_level, short today_level, short shenqi_level, unsigned int last_flush_timestamp, long long store_exp)
{
	m_role = role;

	m_pass_level = pass_level;
	m_today_level = today_level;
	m_pata_shenqi_level = shenqi_level;

	unsigned int now = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	if (last_flush_timestamp <= 0)
	{
		m_next_flush_exp_timestamp = now + SECOND_PER_MIN;
	}
	else
	{
		m_next_flush_exp_timestamp = last_flush_timestamp + SECOND_PER_MIN;
	}

	const PataNewShenqiConfig *shenqi_cfg = LOGIC_CONFIG->GetPataFbNewCfg().GetShenqiCfgByLevel(m_pata_shenqi_level);
	if (nullptr != shenqi_cfg)
	{
		long long temp_exp = store_exp + shenqi_cfg->add_exp_per_min * ((now - last_flush_timestamp) / SECOND_PER_MIN);
		m_shenqi_store_exp = (temp_exp > shenqi_cfg->exp_max ? shenqi_cfg->exp_max : temp_exp);
	}
}

void RolePataFBNew::GetInitParam(short *pass_level, short *today_level, short *shenqi_level, unsigned int *last_flush_timestamp, long long *store_exp)
{
	*pass_level = m_pass_level;
	*today_level = m_today_level;
	*shenqi_level = m_pata_shenqi_level;
	*last_flush_timestamp = m_next_flush_exp_timestamp - SECOND_PER_MIN;
	*store_exp = m_shenqi_store_exp;
}

void RolePataFBNew::OnRoleLogin()
{
	this->SendAllInfo();
	this->SendPataNewShenqiInfo();
}

void RolePataFBNew::Update(unsigned int now)
{
	if (now >= m_next_flush_exp_timestamp)
	{
		m_next_flush_exp_timestamp = now + SECOND_PER_MIN;
		const PataNewShenqiConfig *shenqi_cfg = LOGIC_CONFIG->GetPataFbNewCfg().GetShenqiCfgByLevel(m_pata_shenqi_level);
		if (nullptr != shenqi_cfg)
		{
			m_shenqi_store_exp += shenqi_cfg->add_exp_per_min;
			m_shenqi_store_exp = (m_shenqi_store_exp > shenqi_cfg->exp_max ? shenqi_cfg->exp_max : m_shenqi_store_exp);
		}
	}
}

void RolePataFBNew::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (0 != m_today_level)
	{
		m_today_level = 0;
		this->SendAllInfo();
	}
}

bool RolePataFBNew::CanEnter(int level)
{
	if (level <= m_today_level || level > m_pass_level + 1)
	{
		return false;
	}

	const PataNewLevelConfig *level_cfg = LOGIC_CONFIG->GetPataFbNewCfg().GetLevelCfgByLevel(level);
	if (NULL == level_cfg)
	{
		return false;
	}

	return true;
}

void RolePataFBNew::OnFinish(int level)
{
	const PataNewLevelConfig *level_cfg = LOGIC_CONFIG->GetPataFbNewCfg().GetLevelCfgByLevel(level);
	if (NULL == level_cfg)
	{
		return;
	}

	m_today_level = level;

	int old_pass_level = m_pass_level;
	if (m_pass_level < level)
	{
		m_pass_level = level;

		m_role->GetMojieSkill()->CheckActiveSkill(m_pass_level);

		m_role->GetKnapsack()->PutListOrMail(level_cfg->first_reward_list, PUT_REASON_PATAFB_NEW_PASS_REWARD);

		if (this->ActiveShenqiLevel(m_pass_level))
		{
			m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_PATA_NEW_SHENQI);
		}

		m_role->AddExp(level_cfg->first_reward_exp, "PataFBNew");
	}
	else
	{
		m_role->AddExp(level_cfg->reward_exp, "PataFBNew");
	}
	m_role->GetKnapsack()->PutListOrMail(level_cfg->normal_reward_list, PUT_REASON_PATAFB_NEW_PASS_REWARD);

	m_role->GetDayCounter()->DayCountSet(DayCounter::DAYCOUNT_ID_FB_PATA_NEW, 1);
	//m_role->GetTitleManager()->RecalPataFbNewTitle(); // 不给称号

	this->SendAllInfo();

	EventHandler::Instance().OnPataFBNewPassLevel(m_role, old_pass_level, level);
	gamelog::g_log_fb.printf(LL_INFO, "RolePataFBNew::OnFinish user[%d, %s] role_level[%d], pass_level[%d]",
		m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), level);
}

void RolePataFBNew::AutoFBReq()
{
	Scene *scene = m_role->GetScene();
	if (NULL == scene)
	{
		return;
	}

	if (Scene::SCENE_TYPE_PATA_FB_NEW == scene->GetSceneType())
	{
		m_role->NoticeNum(errornum::EN_FB_OPERATE_LIMIT);
		return;
	}

	if (m_today_level >= m_pass_level)
	{
		return;
	}

	long long reward_exp = 0;
	for (int i = m_today_level + 1; i <= m_pass_level && i < 1000; i++)
	{
		const PataNewLevelConfig *level_cfg = LOGIC_CONFIG->GetPataFbNewCfg().GetLevelCfgByLevel(i);
		if (NULL == level_cfg)
		{
			continue;
		}

		reward_exp += level_cfg->reward_exp;
		m_role->GetKnapsack()->PutListOrMail(level_cfg->normal_reward_list, PUT_REASON_PATAFB_NEW_PASS_REWARD);

		m_role->GetDayCounter()->DayCountSet(DayCounter::DAYCOUNT_ID_FB_PATA_NEW, 1);

		//EventHandler::Instance().OnPassPataFBNew(m_role);
	}

	m_today_level = m_pass_level;
	m_role->AddExp(reward_exp, "AutoPataFBNew");

	this->SendAllInfo();

	gamelog::g_log_fb.printf(LL_INFO, "RolePataFBNew::AutoFBReq user[%d, %s] role_level[%d], pass_level[%d]",
		m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), m_today_level);
}

void RolePataFBNew::SendAllInfo()
{
	static Protocol::SCPataFbNewAllInfo cmd;
	cmd.pass_level = m_pass_level;
	cmd.today_level = m_today_level;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&cmd, sizeof(cmd));
}

bool RolePataFBNew::ActiveShenqiLevel(int pata_level)
{
	const PataNewLevelConfig *level_cfg = LOGIC_CONFIG->GetPataFbNewCfg().GetLevelCfgByLevel(pata_level);
	if (nullptr == level_cfg)
	{
		return false;
	}

	const PataNewShenqiConfig *shenqi_next_level_cfg = LOGIC_CONFIG->GetPataFbNewCfg().GetShenqiCfgByLevel(m_pata_shenqi_level + 1);
	if (nullptr == shenqi_next_level_cfg)
	{
		return false;
	}

	if (pata_level >= shenqi_next_level_cfg->need_pata_level)
	{
		++m_pata_shenqi_level;
		this->SendPataNewShenqiInfo();

		return true;
	}

	return false;
}

void RolePataFBNew::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();

		{
			// 神器等级加成
			const PataNewShenqiConfig *shenqi_cfg = LOGIC_CONFIG->GetPataFbNewCfg().GetShenqiCfgByLevel(m_pata_shenqi_level);
			if (nullptr != shenqi_cfg)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += shenqi_cfg->maxhp;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += shenqi_cfg->gongji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += shenqi_cfg->fangyu;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += shenqi_cfg->mingzhong;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += shenqi_cfg->shanbi;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += shenqi_cfg->baoji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += shenqi_cfg->jianren;
			}
		}
	}

	m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_PATA_NEW_SHENQI, m_attrs_add);
	base_add.Add(m_attrs_add.m_attrs);
}

void RolePataFBNew::GetShenqiExp()
{
	if (m_shenqi_store_exp <= 0)
	{
		return;
	}

	long long temp_exp = m_shenqi_store_exp;

	m_role->AddExp(m_shenqi_store_exp, "PataFBNewShenqiExp");

	m_shenqi_store_exp = 0;

	this->SendPataNewShenqiInfo();

	m_role->NoticeNum(noticenum::NT_PATA_FB_NEW_GET_SHENQI_EXP_SUCCESS);

	gamelog::g_log_fb.printf(LL_INFO, "RolePataFBNew::GetShenqiExp user[%d, %s] role_level[%d], get_exp[%lld]",
		m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), temp_exp);
}

void RolePataFBNew::SendPataNewShenqiInfo()
{
	static Protocol::SCPataFbNewShenQiInfo msg;

	msg.next_flush_exp_timestamp = m_next_flush_exp_timestamp + 1;  // +1 防止两端的时间误差
	msg.shenqi_level = m_pata_shenqi_level;
	msg.exp = m_shenqi_store_exp;

	SEND_TO_ROLE(m_role, msg);
}

int RolePataFBNew::GetAddExpPer()
{
	const PataNewShenqiConfig *shenqi_level_cfg = LOGIC_CONFIG->GetPataFbNewCfg().GetShenqiCfgByLevel(m_pata_shenqi_level);
	if (nullptr == shenqi_level_cfg)
	{
		return 0;
	}

	return shenqi_level_cfg->add_exp_per;
}
