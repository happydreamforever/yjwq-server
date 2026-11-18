#include <stdlib.h>
#include <time.h>
#include <vector>
#include "world.h"
#include "challengefield.hpp"
#include "challengeuser.hpp"
#include "rmibackobjdef.h"
#include "internalcomm.h"
#include "engineadapter.h"
#include "servercommon/errornum.h"
#include "servercommon/string/globalstr.h"
#include "servercommon/serverclmempool.h"
#include "servercommon/internalprotocal/ggprotocal.h"
#include "global/rmibackobjdef.h"
#include "obj/character/role.h"
#include "serverlogic.h"
#include "config/logicconfigmanager.hpp"
#include "global/challengefield/challengefieldconfig.hpp"
#include "servercommon/serverconfig/localconfig.hpp"
#include "config/joinlimitconfig.hpp"
#include "other/vip/vipconfig.hpp"
#include "servercommon/string/gameworldstr.h"
#include "gamelog.h"
#include "servercommon/struct/skilllistparam.h"
#include "scene/activityshadow/activityshadow.hpp"
#include "global/worldstatus/worldstatus.hpp"
#include "globalconfig/globalconfig.h"
#include "item/knapsack.h"
#include "other/vip/vip.hpp"
#include "other/shop/roleshop.hpp"
#include "other/capability/capability.hpp"
#include "other/rolestatus/rolestatusmanager.hpp"
#include "other/sublock/sublock.hpp"
#include "other/event/eventhandler.hpp"
#include "servercommon/struct/structcommon.h"
#include "other/achieve/title/titlemanager.hpp"
#include "other/wing/wingmanager.hpp"
#include "other/route/mailroute.hpp"
#include "servercommon/string/gameworldstr.h"
#include "other/greatesoldier/greatesoldier.hpp"

ChallengeField & ChallengeField::Instance()
{
	static ChallengeField cf;
	return cf;
}

ChallengeField::ChallengeField()
	: m_data_state(CHALLENGE_FIELD_DATA_STATE_INVALID), m_is_first(true), m_rankuser_num(0), m_rankuser_list(NULL), m_dirty_mark(NULL), m_old_state(NULL), m_is_change(false), 
	m_last_save_time(0), m_last_check_give_lucky_reward_timestamp(0), m_last_check_give_rank_reward_timestamp(0)
{
	this->ResizeUserList(CHALLENGE_FIELD_ONCE_OPER_USER_COUNT);
}

ChallengeField::~ChallengeField()
{
	for (int i = 0; i < m_rankuser_num; i++)
	{
		if (NULL != m_rankuser_list[i])
		{
			delete m_rankuser_list[i];
		}
	}

	if (NULL != m_rankuser_list)
	{
		ServerMsgMem *tmp = (ServerMsgMem*)m_rankuser_list;
		delete []tmp;
		tmp = (ServerMsgMem*)m_dirty_mark;
		delete []tmp;
		tmp = (ServerMsgMem*)m_old_state;
		delete []tmp;
	}

	m_rankuser_num = 0;
}

void ChallengeField::ResizeUserList(int size)
{
	if (m_rankuser_num >= size) return;

	ChallengeUser **rankuser_list_new = (ChallengeUser **)(new ServerMsgMem[sizeof(ChallengeUser*) * size]);
	bool *dirty_mark_new = (bool *)(new ServerMsgMem[sizeof(bool) * size]);
	bool *old_state_new = (bool *)(new ServerMsgMem[sizeof(bool) * size]);

	memset(rankuser_list_new, 0, sizeof(ChallengeUser *) * size);
	memset(dirty_mark_new, 0, sizeof(bool) * size);
	memset(old_state_new, 0, sizeof(bool) * size);

	if (NULL != m_rankuser_list)
	{
		memcpy(rankuser_list_new, m_rankuser_list, sizeof(ChallengeUser*) * m_rankuser_num);
		memcpy(dirty_mark_new, m_dirty_mark, sizeof(bool) * m_rankuser_num);
		memcpy(old_state_new, m_old_state, sizeof(bool) * m_rankuser_num);

		ServerMsgMem *tmp = (ServerMsgMem*)m_rankuser_list;
		delete []tmp;
		tmp = (ServerMsgMem*)m_dirty_mark;
		delete []tmp;
		tmp = (ServerMsgMem*)m_old_state;
		delete []tmp;
	}

	m_rankuser_list = rankuser_list_new;
	m_dirty_mark = dirty_mark_new;
	m_old_state = old_state_new;

	m_rankuser_num = size;
}

bool ChallengeField::OnServerStart()
{
	return this->LoadChallengeUser(-1);
}

bool ChallengeField::LoadChallengeUser(int rank_from)
{
	if (this->IsLoadFinish()) return false;
	
	m_data_state = CHALLENGE_FIELD_DATA_STATE_LOADING;

	RMIInitChallengeUserObjectImpl *impl = new RMIInitChallengeUserObjectImpl();
	impl->challenge_field = this;

	RMIGlobalClient gc;
	gc.__bind_session(InternalComm::Instance().GetDBHandler().GetGlobalDB());  
	return gc.InitChallengeUserAsyn(rank_from, impl);
}

void RMIInitChallengeUserObjectImpl::InitChallengeUserRet(int ret, const ChallengeUserListParam &challenge_user_p)
{
	if (0 != ret)
	{
		printf("ChallengeField::Init Failed ret:%d \n", ret);
		ServerLogic::GetInstServerLogic()->StopServer();
		return;
	}

	int next_rank_from = -1;

	for (int i = 0; i < challenge_user_p.count && i < CHALLENGE_FIELD_ONCE_OPER_USER_COUNT; i++)
	{
		if (!challenge_field->InitChallengeUser(challenge_user_p.user_list[i]))
		{
			printf("ChallengeField::InitChallengeUser Failed\n");
			ServerLogic::GetInstServerLogic()->StopServer();
			return;
		}

		if (challenge_user_p.user_list[i].rankpos > next_rank_from)
		{
			next_rank_from = challenge_user_p.user_list[i].rankpos;
		}
	}

	if (challenge_user_p.count > 0)
	{
		challenge_field->LoadChallengeUser(next_rank_from);
	}
	else
	{
		challenge_field->LoadChallengeUserSucc();
	}
}

bool ChallengeField::InitChallengeUser(const ChallengeUserListParam::ChallengeUserAttr &user_attr)
{
	int rankpos = user_attr.rankpos;
	if (rankpos < 0 || rankpos >= CHALLENGE_FIELD_MAX_USER)
	{
		gamelog::g_log_serious_error.printf(LL_CRITICAL, "[ChallengeField::Init][rankpos:%d role_id:%d is invalid]", rankpos, user_attr.role_id);
		return false;
	}

	if (rankpos >= 0 && rankpos < m_rankuser_num && NULL != m_rankuser_list[rankpos])
	{	
		gamelog::g_log_serious_error.printf(LL_CRITICAL, "[ChallengeField::Init][rankpos:%d repeat]", rankpos);
		return false;
	}

	if (user_attr.role_id != user_attr.challenge_p.role_id)
	{
		gamelog::g_log_serious_error.printf(LL_CRITICAL, "[ChallengeField::Init][rankpos:%d role_id:%d is not match with ChallengeParam.role_id:%d]", rankpos, user_attr.role_id, user_attr.challenge_p.role_id);
		return false;
	}

	if (m_rankpos_map.end() == m_rankpos_map.find(IntToUid(user_attr.role_id)))
	{
		ChallengeUser *challenge_user = new ChallengeUser(this);
		challenge_user->Init(user_attr);
		this->SetChallengeUser(rankpos, challenge_user, true);
	}
	else
	{
		// 容错处理，防止数据库里边一个role_id有2个以上排名
		this->SetChallengeUser(rankpos, NULL, false);
	}

	m_old_state[rankpos] = true;

	return true;
}

void ChallengeField::LoadChallengeUserSucc()
{
	m_data_state = CHALLENGE_FIELD_DATA_STATE_LOAD_FINISH;
	m_last_save_time = EngineAdapter::Instance().Time();

	if (m_rankpos_map.empty())
	{
		const std::vector<ChallengeFieldRobotConfig> &robot_name_vector = LOGIC_CONFIG->GetChallengeFieldCfg().GetChallengeFieldRobotName();
		
		int robot_num = static_cast<int>(robot_name_vector.size());
		if (robot_num >= ChallengeFieldRobotConfig::CONFIG_ITEM_MAX_COUNT)
		{
			robot_num = ChallengeFieldRobotConfig::CONFIG_ITEM_MAX_COUNT;
		}

		for (int i = 0; i < robot_num; ++ i)
		{
			ChallengeFieldRobotConfig robot_cfg = robot_name_vector[i];

			UserID user_id(CHALLENGE_FIELD_ROBOT_SERVER_ID, i + 1);
			ChallengeParam param;
			{
				param.plat_type = LocalConfig::Instance().GetPlatType();
				param.role_id = UidToInt(user_id);
				SNPRINTF(param.role_name, sizeof(param.role_name), "%s", robot_cfg.robot_name);
				param.avatar = 0;
				//if (robot_cfg.is_sex_common)
				//{
				//	param.sex = static_cast<char>(rand() % SEX_MAX);
				//}
				//else
				//{
				//	param.sex = static_cast<char>(robot_cfg.robot_sex);
				//}

				if (PROF_TYPE_PROF_4 >= PROF_TYPE_PROF_1)
				{
					param.prof = PROF_TYPE_PROF_1 + rand() % (PROF_TYPE_PROF_4 - PROF_TYPE_PROF_1 + 1);
				}

				if (param.prof == PROF_TYPE_PROF_1 || param.prof == PROF_TYPE_PROF_3)
				{
					param.sex = MALE;
				}
				else 
				{
					param.sex = FEMALE;
				}

				param.camp = 0;
				param.move_speed = BIRTH_MOVESPEED_BASE;
				param.vip_level = 0;

				int rank = i + 1;
				
				if (robot_num <= 0) continue;

				float rate = 1 - (rank - 1) / (robot_num * 1.0f);
				param.level = 130 + static_cast<int>(70 * rate);
				if (param.level < 0) param.level = 1;

				int x = robot_num - rank;

				if (x < 980)
				{
					param.capability = static_cast<Attribute>(5000.0 + 145000.0 * (2.0 * x  * x + 1000.0 * x - 1002.0) / (2.0 * robot_num * robot_num + 1000.0 * robot_num - 1002)) * 3;
				}
				else
				{
					param.capability = static_cast<Attribute>(-8.413 * pow((robot_num - x), 3) + 969.9 * pow((robot_num - x), 2) - 29019 * (robot_num - x) + 415325) * 3;
				}

				param.max_hp = static_cast<int>(param.capability * 1.167827);
				param.gongji = static_cast<int>(param.capability * 0.09285);
				param.fangyu = static_cast<int>(param.capability * 0.03714);
				param.mingzhong = static_cast<int>(param.capability * 0.01857);
				param.shanbi = static_cast<int>(param.capability * 0.014856);
				param.baoji = static_cast<int>(param.capability * 0.027855);
				param.jianren = static_cast<int>(param.capability * 0.034819);
				param.fujiashanghai = static_cast<int>(param.capability * 0.044916);
				param.dikangshanghai = 0;
				param.jingzhun_per = 0;
				param.baoji_per = 0;
				param.kangbao_per = 0;
				param.pofang_per = 0;
				param.mianshang_per= 0;
				param.constant_zengshang = 0;
				param.constant_mianshang = 0;

				int skill_level = param.level / 10;
				if (skill_level <= 0) skill_level = 1;

				param.guild_post = 0;
				param.guild_id = INVALID_GUILD_ID;
				memset(param.guild_name, 0, sizeof(param.guild_name));
				param.avatar_timestamp = 0;

				{
					// 外观信息
					UNSTD_STATIC_CHECK(CAMP_TYPE_MAX > 1);
					UNSTD_STATIC_CHECK(PROF_TYPE_PROF_NO_LIMIT >= 5);
					
					static ItemID item_id_list[] = { 0, 8110, 8210, 8310, 8410 };

					param.appearance.wuqi_id = 0;
					if (param.prof >= 0 && param.prof < static_cast<char>(sizeof(item_id_list) / sizeof(item_id_list[0]))) 
					{
						param.appearance.wuqi_id = item_id_list[(int)param.prof];
					}

					param.appearance.wing_used_imageid = 1 + rand() % 5;

					{
						// 个人技能信息
						param.skill_list[0].skill_id = param.prof * 100 + 21;
						param.skill_list[0].level = skill_level;

						param.skill_list[1].skill_id = param.prof * 100 + 31;
						param.skill_list[1].level = skill_level;

						param.skill_list[2].skill_id = param.prof * 100 + 41;
						param.skill_list[2].level = skill_level;

						param.skill_list[3].skill_id = param.prof * 100 + 11;
						param.skill_list[3].level = skill_level;

						param.skill_list[4].skill_id = 5;
						param.skill_list[4].level = skill_level;
					}
				}
			}

			{
				// 机器人数据插入到榜单
				int rankuser_index = -1;
				ChallengeUser *challenge_user = this->GetChallengeUser(user_id, &rankuser_index);

				if (NULL == challenge_user)
				{
					if (static_cast<int>(m_rankpos_map.size()) < CHALLENGE_FIELD_MAX_USER)
					{
						int rankpos = (int)m_rankpos_map.size();
						challenge_user = this->CreateChallengeUser(user_id, param);
						this->SetChallengeUser(rankpos, challenge_user);
					}
				}
			}
		}
	}
}

void ChallengeField::OnServerStop()
{
	this->CheckSave(EngineAdapter::Instance().Time() + CHALLENGE_FIELD_SAVE_INTERVAL * 2);
}

void ChallengeField::Init(const ChallengeFieldDataParam &data_param)
{
	m_challenge_field_data = data_param;

	if (0 == m_challenge_field_data.next_give_luckyreward_timestamp)
	{
		int next_give_rank_reward_interval = EngineAdapter::Instance().NextDayInterval(CHALLENGE_FIELD_GIVE_RANK_REWARD_HOUR, 0, 0);
		m_challenge_field_data.next_give_luckyreward_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time() + next_give_rank_reward_interval);
		
		this->GenrateLuckyRankPos();
	}

	if (0 == m_challenge_field_data.next_give_rankreward_timestamp)
	{
		int reward_percent = 0;
		unsigned int next_give_rankreward_timestamp = LOGIC_CONFIG->GetChallengeFieldCfg().CalNextRankRewadTime(&reward_percent);

		m_challenge_field_data.next_give_rankreward_timestamp = next_give_rankreward_timestamp;
		m_challenge_field_data.rankreward_percent = reward_percent;
	}
}

void ChallengeField::GetInitParam(ChallengeFieldDataParam *data_param)
{
	*data_param = m_challenge_field_data;
}

void ChallengeField::Update(unsigned long interval, time_t now_second)
{
	if (!this->IsLoadFinish()) return;

	if (m_is_first)
	{
		m_is_first = false;

		for (int i = 0; i < m_rankuser_num; ++ i)
		{
			if (NULL != m_rankuser_list[i])
			{
				this->RandOpponentHelper(m_rankuser_list[i]->GetUserID());
			}
		}
	}

	this->CheckSave(now_second);

	//this->CheckGiveLuckyReward(now_second);
	this->CheckGiveRankReward(now_second);
}

void ChallengeField::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid != now_dayid)
	{
		for (RankPosMapIt it = m_rankpos_map.begin(); m_rankpos_map.end() != it; ++ it)
		{
			int rank_pos = it->second;
			if (rank_pos >= 0 && rank_pos < m_rankuser_num && NULL != m_rankuser_list[rank_pos])
			{
				m_rankuser_list[rank_pos]->OnDayChange(old_dayid, now_dayid);
				this->SetDirty(rank_pos);
			}
		}
	}
}

void ChallengeField::SetDirty(int rankpos)
{
	if (rankpos >= 0 && rankpos < m_rankuser_num)
	{
		m_dirty_mark[rankpos] = true;
		m_is_change = true;
	}
}

void ChallengeField::GetChangeList(ChallengeUserListParam *p, int rank_begin, int *rank_end) const
{
	if (!m_is_change || rank_begin < 0 || rank_begin >= m_rankuser_num)
	{
		p->count = 0;
		return;
	}

	int count = 0;
	int i = 0;
	for (i = rank_begin; i < m_rankuser_num && count < CHALLENGE_FIELD_ONCE_OPER_USER_COUNT; ++i)
	{
		if (m_dirty_mark[i])
		{
			if (NULL == m_rankuser_list[i])
			{
				if (!m_old_state[i]) continue;

				p->user_list[count].change_state = structcommon::CS_DELETE;
				p->user_list[count].rankpos = i;
				p->user_list[count].role_id = 0;
			}
			else
			{
				p->user_list[count].change_state = m_old_state[i] ? structcommon::CS_UPDATE : structcommon::CS_INSERT;
				p->user_list[count].rankpos = i;
				p->user_list[count].role_id = UidToInt(m_rankuser_list[i]->GetUserID());

				m_rankuser_list[i]->GetAttr(&p->user_list[count]);
			}

			++ count;
		}
	}

	p->count = count;
	if (NULL != rank_end) *rank_end = i;
}

void ChallengeField::ClearDirtyMark(int rank_begin, int rank_end)
{
	if (m_is_change)
	{
		if (rank_begin >= 0 && rank_begin < m_rankuser_num && rank_end >= 0 && rank_end <= m_rankuser_num && rank_begin < rank_end)
		{
			for (int i = rank_begin; i < rank_end; ++i)
			{
				m_dirty_mark[i] = false;
				m_old_state[i] = (NULL != m_rankuser_list[i]);
			}

			if (rank_end >= m_rankuser_num) m_is_change = false;
		}
	}
}

void ChallengeField::CheckSave(time_t now_second)
{
	UNSTD_STATIC_CHECK(CHALLENGE_FIELD_ONCE_OPER_USER_COUNT > 0);

	if (!this->IsLoadFinish()) return;

	if (now_second >= m_last_save_time + CHALLENGE_FIELD_SAVE_INTERVAL)
	{
		if (m_is_change)
		{
			static ChallengeUserListParam p;
			int rank_begin = 0, rank_end = 0;

			int loop_count = 0;
			while (++ loop_count <= 128)
			{
				this->GetChangeList(&p, rank_begin, &rank_end);
				
				if (p.count > 0)
				{
					RMISaveChallengeUserObjectImpl *impl = new RMISaveChallengeUserObjectImpl();

					RMIGlobalClient gc;
					gc.__bind_session(InternalComm::Instance().GetDBHandler().GetGlobalDB());  
					if (gc.SaveChallengeUserAsyn(p, impl))
					{
						this->ClearDirtyMark(rank_begin, rank_end);
					}
					else
					{
						break;
					}

					rank_begin = rank_end;
				}
				else
				{
					m_is_change = false;
					break;
				}
			};
		}

		m_last_save_time = now_second;
	}
}

int ChallengeField::GetFreeRankPosSlot()
{
	for (int i = 0; i < m_rankuser_num; ++ i)
	{
		if (NULL == m_rankuser_list[i]) return i;
	}

	return -1;
}

ChallengeUser * ChallengeField::CreateChallengeUser(const UserID &user_id, const ChallengeParam &challenge_p)
{
	static ChallengeUserListParam::ChallengeUserAttr attr;

	attr.rankpos = -1;
	attr.role_id = UidToInt(user_id);
	attr.challenge_p = challenge_p;
	attr.challenge_p.role_id = UidToInt(user_id);

	ChallengeUser *challenge_user = new ChallengeUser(this);
	challenge_user->Init(attr);

	return challenge_user;
}

void ChallengeField::SetChallengeUser(int rankpos, ChallengeUser *challenge_user, bool is_init, bool need_reset_opponen)
{
	if (rankpos >= 0 && rankpos < CHALLENGE_FIELD_MAX_USER)
	{
		if (rankpos >= m_rankuser_num)
		{
			UNSTD_STATIC_CHECK(CHALLENGE_FIELD_INCREASE_STEP > 0);

			int new_size = (rankpos / CHALLENGE_FIELD_INCREASE_STEP + 1) * CHALLENGE_FIELD_INCREASE_STEP;
			if (new_size > CHALLENGE_FIELD_MAX_USER) new_size = CHALLENGE_FIELD_MAX_USER;
			this->ResizeUserList(new_size);
		}

		m_rankuser_list[rankpos] = challenge_user;

		if (NULL != challenge_user)
		{
			m_rankpos_map[challenge_user->GetUserID()] = rankpos;
			challenge_user->SetRankPos(rankpos, is_init, need_reset_opponen);

			this->OnRankPosChange(challenge_user->GetUserID(), rankpos);
		}

		if (!is_init) this->SetDirty(rankpos);
	}
}

ChallengeUser * ChallengeField::GetChallengeUser(const UserID &user_id, int *p_rankpos)
{
	RankPosMapIt it = m_rankpos_map.find(user_id);
	if (it != m_rankpos_map.end())
	{
		int rank_pos = it->second;
		if (rank_pos >= 0 && rank_pos < m_rankuser_num)
		{
			ChallengeUser *challenge_user = m_rankuser_list[rank_pos];
			if (NULL != challenge_user && challenge_user->GetUserID() == user_id && challenge_user->GetRankPos() == rank_pos)
			{
				if (NULL != p_rankpos) *p_rankpos = rank_pos;
				return challenge_user;
			}
		}
	}

	return NULL;
}

void ChallengeField::GMSetEmemySelf(Role *role, int percent)
{
	if (nullptr == role) return;

	ChallengeUser *challenge_user = this->GetChallengeUser(role->GetUserId());
	if (nullptr == challenge_user) return;

	int rankpos = (int)m_rankpos_map.size();

	UserID user_id(CHALLENGE_FIELD_ROBOT_SERVER_ID, rankpos);
	ChallengeParam param = challenge_user->GetChallengeParam();
	ChallengeParam copy_param = param;
	copy_param.role_id = UidToInt(user_id);
	copy_param.capability = static_cast<int>(role->GetCapability()->GetTotalCapability() * (percent / 100.0f));
	SNPRINTF(copy_param.role_name, sizeof(copy_param.role_name), "robot_%s", role->GetName());

	{
		// 机器人数据插入到榜单
		int rankuser_index = -1;
		ChallengeUser *challenge_user = this->GetChallengeUser(user_id, &rankuser_index);

		if (NULL == challenge_user)
		{
			if (static_cast<int>(m_rankpos_map.size()) < CHALLENGE_FIELD_MAX_USER)
			{
				
				challenge_user = this->CreateChallengeUser(user_id, copy_param);
				this->SetChallengeUser(rankpos, challenge_user);
			}
		}
	}

	ChallengeFieldOpponentInfo opponent_userid_list[CHALLENGE_FIELD_OPPONENT_MAX];
	opponent_userid_list[0].user_id = user_id;
	opponent_userid_list[0].rank_pos = rankpos;

	challenge_user->ResetOpponentUserList(opponent_userid_list);
	challenge_user->SetOpponentUser(0);

	return;
}


ChallengeUser * ChallengeField::GetChallengeUserByPos(int pos)
{
	if (pos >= 0 && pos < m_rankuser_num)
	{
		if (NULL != m_rankuser_list[pos] && m_rankuser_list[pos]->GetRankPos() == pos)
		{
			return m_rankuser_list[pos];
		}
	}

	return NULL;
}

void ChallengeField::OnUserLevelChange(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	ChallengeUser *challenge_user = this->GetChallengeUser(role->GetUserId());
	if (NULL == challenge_user)
	{
		if (LOGIC_CONFIG->GetJoinLimitConfig().CanJoinOther(JLMT_OTHER_CHALLENGE_FIELD, role))
		{
			this->OnSyncChallengeParam(role);
		}
	}
}

void ChallengeField::OnUserLogin(Role *role)
{
	ChallengeUser *challenge_user = this->GetChallengeUser(role->GetUserId());
	if (NULL != challenge_user)
	{
		challenge_user->SendChallengeReportInfo();
		challenge_user->SendChallengeUserInfo();
	}
}

void ChallengeField::OnUserLogout(Role *role)
{
	ChallengeUser * challenge_user = this->GetChallengeUser(role->GetUserId());
	if (NULL != challenge_user)
	{
		challenge_user->SetLastOnlineTime();
	}
}

void ChallengeField::OnSyncChallengeParam(Role *role)
{
	if (!this->IsLoadFinish()) return;

	if (NULL == role)
	{
		return;
	}

	int rankuser_index = -1;
	ChallengeParam challenge_param = this->ConstructChallengeParam(role);
	ChallengeUser *challenge_user = this->GetChallengeUser(role->GetUserId(), &rankuser_index);

	if (NULL != challenge_user)
	{
		challenge_user->OnSyncChallengeParam(challenge_param);

		{
			// 如果角色上榜，同步榜单的角色信息
			for (int i = 0; i < CHALLENGE_FIELD_TOP_RANKER_ITEM_NUM; ++ i)
			{
				if (m_msg_rank_info.rank_list[i].user_id == challenge_param.role_id)
				{
					Protocol::SCChallengeFieldRankInfo::RankItem &rank_item = m_msg_rank_info.rank_list[i];

					rank_item.capability = challenge_param.capability;
					F_STRNCPY(rank_item.user_name, challenge_param.role_name, sizeof(GameName));
					rank_item.sex = challenge_param.sex;
				}
			}
		}
	}
	else 
	{
		if (static_cast<int>(m_rankpos_map.size()) < CHALLENGE_FIELD_MAX_USER)
		{
			int rankpos = (int)m_rankpos_map.size();
			if (rankpos >= 0 && rankpos < m_rankuser_num && NULL != m_rankuser_list[rankpos])
			{
				rankpos = this->GetFreeRankPosSlot();
				if (rankpos < 0 || rankpos >= m_rankuser_num || NULL != m_rankuser_list[rankpos])
				{
					return;
				}
			}

			challenge_user = this->CreateChallengeUser(role->GetUserId(), challenge_param);
			this->SetChallengeUser(rankpos, challenge_user);
		}
	}
}

void ChallengeField::OnChallengeResult(UserID sponsor_userid, UserID opponent_userid, bool is_sponsor_win)
{
	if (INVALID_USER_ID == sponsor_userid || INVALID_USER_ID == opponent_userid)
	{
		return;
	}

	int sponsor_rankpos = -1;
	ChallengeUser *sponsor_user = this->GetChallengeUser(sponsor_userid, &sponsor_rankpos);
	if (NULL == sponsor_user) 
	{
		return;
	}

	int opponent_rankpos = -1;
	ChallengeUser *opponent_user = this->GetChallengeUser(opponent_userid, &opponent_rankpos);
	if (NULL == opponent_user) 
	{
		return;
	}

	if (is_sponsor_win)
	{
		if (sponsor_rankpos > opponent_rankpos &&
			sponsor_rankpos >= 0 && sponsor_rankpos < m_rankuser_num &&
			opponent_rankpos >= 0 && opponent_rankpos < m_rankuser_num)
		{
			this->SetChallengeUser(opponent_rankpos, sponsor_user, false, true);
			this->SetChallengeUser(sponsor_rankpos, opponent_user, false, true);

			if (sponsor_user->GetRankPos() < 20)
			{
				int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_challenge_field_rank_pos_first_changed,
					UidToInt(sponsor_user->GetUserID()), sponsor_user->GetName(), (int)sponsor_user->GetCamp(), sponsor_user->GetRankPos() + 1,
					UidToInt(opponent_user->GetUserID()), opponent_user->GetName(), (int)opponent_user->GetCamp());
				if (length > 0)
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}

			Role *opponent_role = World::GetInstWorld()->GetSceneManager()->GetRole(opponent_userid);
			if (NULL != opponent_role)
			{
				Protocol::SCChallengeFieldBeDefeatNotice cfbdn;
				EngineAdapter::Instance().NetSend(opponent_role->GetNetId(), (const char *)&cfbdn, sizeof(cfbdn));

				static MailContentParam contentparam; contentparam.Reset();
				int length1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_challenge_field_rank_drop_subject);
				int length2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_challenge_field_rank_drop_content, sponsor_user->GetName());
				if (length1 > 0 && length2 > 0)
				{
					MailRoute::MailToUser(opponent_userid, SYSTEM_MAIL_REASON_INVALID, contentparam);
				}
			}
		}
	}

	{
		// 加积分
		int win_add_jifen = LOGIC_CONFIG->GetChallengeFieldCfg().GetOtherCfg().win_add_jifen;
		int lose_add_jifen = LOGIC_CONFIG->GetChallengeFieldCfg().GetOtherCfg().lose_add_jifen;

		if (is_sponsor_win)
		{
			sponsor_user->AddJifen(win_add_jifen);
			sponsor_user->OnWin(true);
			opponent_user->OnFail();
		}
		else
		{
			sponsor_user->AddJifen(lose_add_jifen);
			sponsor_user->OnFail();
			opponent_user->OnWin();
		}
	}

	{
		Role *sponsor_role = World::GetInstWorld()->GetSceneManager()->GetRole(sponsor_userid);
		if (NULL != sponsor_role)
		{
			int win_add_exp = LOGIC_CONFIG->GetChallengeFieldCfg().GetOtherCfg().win_add_exp;
			int lose_add_exp = LOGIC_CONFIG->GetChallengeFieldCfg().GetOtherCfg().lose_add_exp;
			int win_add_guanghui = LOGIC_CONFIG->GetChallengeFieldCfg().GetOtherCfg().win_add_guanghui;
			int lose_add_guanghui = LOGIC_CONFIG->GetChallengeFieldCfg().GetOtherCfg().lose_add_guanghui;

			if (is_sponsor_win)
			{
				sponsor_role->AddExp(sponsor_role->RecalcExp(win_add_exp), "ChallengeField");
				sponsor_role->GetRoleShop()->AddChestShopGuanghui(win_add_guanghui, "1V1ChangeFieldWin");
			}
			else
			{
				sponsor_role->AddExp((sponsor_role->RecalcExp(lose_add_exp)) , "ChallengeField");
				sponsor_role->GetRoleShop()->AddChestShopGuanghui(lose_add_guanghui, "1V1ChangeFieldFail");
			}
		}
	}

	{
		// 增加战报
		unsigned int now_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());

		{
			ChallengeUserReport::ReportItem report_item;
			report_item.is_sponsor = 1;
			report_item.is_win = (is_sponsor_win ? 1 : 0);
			report_item.challenge_time = now_time;
			report_item.target_uid = UidToInt(opponent_userid);
			opponent_user->GetName(report_item.target_name);
			report_item.old_rankpos = sponsor_rankpos;
			report_item.new_rankpos = sponsor_user->GetRankPos();

			sponsor_user->AddReport(report_item);
		}

		{
			ChallengeUserReport::ReportItem report_item;
			report_item.is_sponsor = 0;
			report_item.is_win = (is_sponsor_win ? 0 : 1);
			report_item.challenge_time = now_time;
			report_item.target_uid = UidToInt(sponsor_userid);
			sponsor_user->GetName(report_item.target_name);
			report_item.old_rankpos = opponent_rankpos;
			report_item.new_rankpos = opponent_user->GetRankPos();

			opponent_user->AddReport(report_item);
		}
	}
}

void ChallengeField::OnGetChallengeUserInfo(Role *role)
{
	ChallengeUser *challenge_user = this->GetChallengeUser(role->GetUserId());
	if (NULL != challenge_user)
	{
		challenge_user->SendChallengeUserInfo();
		challenge_user->SendChallengeReportInfo();
	}
}

void ChallengeField::OnResetOpponentReq(Role *role)
{
	this->RandOpponentHelper(role->GetUserId());
	this->OnGetOpponentDetailInfo(role, false);
}

void ChallengeField::OnFightReq(Role *role, int opponent_idx, bool ignore_rank_pos, int rank_pos, bool buy_join_times)
{
	if (NULL == role)
	{
		return;
	}

	ChallengeUser *challenge_user = this->GetChallengeUser(role->GetUserId());
	if (NULL == challenge_user)
	{
		return;
	}

	if (!challenge_user->SetOpponentUser(opponent_idx))
	{
		role->NoticeNum(errornum::EN_CHALLENGE_FIELD_OPPONENT_NOT_EXIST);
		return;
	}

	UserID opponent_userid = challenge_user->GetCurrOpponentUserID();
	ChallengeUser *opponent_user = this->GetChallengeUser(opponent_userid);

	if (NULL == opponent_user)
	{
		role->NoticeNum(errornum::EN_CHALLENGE_FIELD_OPPONENT_NOT_EXIST);
		return;
	}

	if (!ignore_rank_pos)
	{
		if (rank_pos != opponent_user->GetRankPos())
		{
			Protocol::SCChallengeFieldOpponentRankPosChange cforpc;
			cforpc.user_id = UidToInt(opponent_userid);
			cforpc.rank_pos = opponent_user->GetRankPos();
			EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&cforpc, sizeof(cforpc));

			return;
		}
	}

	if (!role->GetRoleStatusManager()->CanEnterFB())
	{
		return;
	}

	if (role->GetGreateSoldier()->IsBianshenStatus())
	{
		role->NoticeNum(errornum::EN_BIANSHEN_LIMIT);
		return;
	}

	const ChallengeFieldOtherConfig &other_cfg = LOGIC_CONFIG->GetChallengeFieldCfg().GetOtherCfg();

	if (challenge_user->GetJoinTimes() >= role->GetCommonDataParam()->challengefield_free_day_time + challenge_user->GetBuyJoinTimes())
	{
		if (!buy_join_times)
		{
			role->NoticeNum(errornum::EN_CHALLENGE_FIELD_JOIN_TIMES_LIMIT);
			return;
		}
		else
		{
			if (role->GetSublock()->CheckHasLock())
			{
				return;
			}

			if (role->GetKnapsack()->IsLock())
			{
				role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
				return;
			}

			int vip_buytimes = LOGIC_CONFIG->GetVipConfig().GetAuthParam(role->GetVip()->GetVipLevel(), VAT_FB_1V1_BUY_TIMES);
			if (challenge_user->GetBuyJoinTimes() >= vip_buytimes)
			{
				role->NoticeNum(errornum::EN_1V1_DAILYTIMES_BUY_TIMES_MAX);
				return;
			}

			long long use_gold = other_cfg.buy_join_times_cost, use_gold_bind = 0;
			if (!role->GetKnapsack()->GetMoney()->UseGold(other_cfg.buy_join_times_cost, "BuyChallengeFieldJoinTimes"))
			{
				role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
				return;
			}

			challenge_user->AddBuyJoinTimes(1);

			gamelog::g_log_challengefield.printf(LL_INFO, "BuyJoinTimes:: user[%d %s], use_gold[%lld], use_gold_bind[%lld], buy_join_times[%d]", 
				role->GetUID(), role->GetName(), use_gold, use_gold_bind, challenge_user->GetBuyJoinTimes());
		}
	}

	int target_scene_id = other_cfg.scene_id;
	Posi target_scene_pos = other_cfg.sponsor_pos;
	int scene_key = role->GetUID();

	if (challenge_user->GetRankPos() < opponent_user->GetRankPos() && role->GetCapability()->GetTotalCapability() >= opponent_user->GetCapability())
	{
		Protocol::SCChallengeFieldWin pro;
		pro.old_rank_pos = challenge_user->GetRankPos();

		challenge_user->OnJoinChallengeField();
		this->OnChallengeResult(role->GetUserId(), opponent_user->GetUserID(), true);

		pro.new_rank_pos = challenge_user->GetRankPos();
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&pro, sizeof(pro));

		EventHandler::Instance().OnEnterChallengeField(role);
	}
	else
	{
		bool ret = World::GetInstWorld()->GetSceneManager()->GoTo(role, target_scene_id, scene_key, target_scene_pos);
		if (!ret)
		{
			role->NoticeNum(errornum::EN_FB_ENTER_FB_ERROR);
		}
		else
		{
			challenge_user->OnJoinChallengeField();
		}
	}
}

void ChallengeField::OnBuyJoinTimes(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	ChallengeUser *challenge_user = this->GetChallengeUser(role->GetUserId());
	if (NULL == challenge_user)
	{
		return;
	}

	if (role->GetSublock()->CheckHasLock())
	{
		return;
	}

	if (role->GetKnapsack()->IsLock())
	{
		role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}
	
	int vip_buytimes = LOGIC_CONFIG->GetVipConfig().GetAuthParam(role->GetVip()->GetVipLevel(), VAT_FB_1V1_BUY_TIMES);
	if (challenge_user->GetBuyJoinTimes() >= vip_buytimes)
	{
		role->NoticeNum(errornum::EN_1V1_DAILYTIMES_BUY_TIMES_MAX);
		return;
	}

	long long use_gold = LOGIC_CONFIG->GetChallengeFieldCfg().GetOtherCfg().buy_join_times_cost, use_gold_bind = 0;
	if (!role->GetKnapsack()->GetMoney()->UseGold(LOGIC_CONFIG->GetChallengeFieldCfg().GetOtherCfg().buy_join_times_cost, "BuyChallengeFieldJoinTimes"))
	{
		role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	challenge_user->AddBuyJoinTimes(1);

	gamelog::g_log_challengefield.printf(LL_INFO, "BuyJoinTimes:: user[%d %s], use_gold[%lld], use_gold_bind[%lld], buy_join_times[%d]", 
		role->GetUID(), role->GetName(), use_gold, use_gold_bind, challenge_user->GetBuyJoinTimes());
}

void ChallengeField::OnFetchJifenReq(Role *role, int seq)
{
	ChallengeUser *challenge_user = this->GetChallengeUser(role->GetUserId());
	if (NULL == challenge_user)
	{
		return;
	}

	challenge_user->OnFetchJifenReward(seq);
}

void ChallengeField::OnGetRankInfo(Role *role)
{
	if (NULL != role)
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&m_msg_rank_info, sizeof(m_msg_rank_info));
	}
}

void ChallengeField::OnGetLuckyInfo(Role *role)
{
// 	if (NULL != role)
// 	{
// 		static Protocol::SCChallengeFieldLuckyPosInfo m_msg_lucky_pos_info;
// 
// 		for (int i = 0; i < CHALLENGE_FIELD_LUCK_RANK_POS_MAX_COUNT; ++ i)
// 		{
// 			m_msg_lucky_pos_info.lucky_rankpos_list[i] = m_challenge_field_data.luck_rank_pos_list[i];
// 
// 			m_msg_lucky_pos_info.lucky_info_list[i].rank_pos = m_challenge_field_data.lucky_user_list[i].rank_pos;
// 			m_msg_lucky_pos_info.lucky_info_list[i].user_id = m_challenge_field_data.lucky_user_list[i].user_id;
// 			F_STRNCPY(m_msg_lucky_pos_info.lucky_info_list[i].user_name, 
// 				m_challenge_field_data.lucky_user_list[i].user_name, sizeof(m_msg_lucky_pos_info.lucky_info_list[i].user_name));
// 		}
// 
// 		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&m_msg_lucky_pos_info, sizeof(m_msg_lucky_pos_info));
// 	}
}

void ChallengeField::OnFetchGuangHui(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	ChallengeUser *challenge_user = this->GetChallengeUser(role->GetUserId());
	if (NULL == challenge_user)
	{
		return;
	}

	if (0 == challenge_user->GetRewardDay())
	{
		role->NoticeNum(errornum::EN_CHALLENGE_FIELD_FETCH_EMPTY);
		return;
	}

	int count = 0;
	const ItemConfigData *reward_item_list = challenge_user->GetRewardItem(&count);
	if (NULL == reward_item_list)
	{
		return;
	}

	if (count > 0)
	{
		if (!role->GetKnapsack()->CheckEmptyGridNoLessThan(count))
		{
			role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			return;
		}

		role->GetKnapsack()->PutList(count, reward_item_list, PUT_REASON_CHALLENGE_FIELD);
		challenge_user->ClearRewardItem();
	}

	int own_guanghui = challenge_user->GetGuangHui();
	if (own_guanghui > 0)
	{
		challenge_user->AddGuangHui(-own_guanghui, "FetchGuangHui");
		role->GetRoleShop()->AddChestShopGuanghui(own_guanghui, "ChallengeFieldGuangHui");
	}

	challenge_user->AddRewradDay(-challenge_user->GetRewardDay());
	challenge_user->SendChallengeUserInfo();
}

void ChallengeField::OnGetOpponentDetailInfo(Role *role, bool is_get_top)
{
	if (NULL == role)
	{
		return;
	}

	ChallengeUser *challenge_user = this->GetChallengeUser(role->GetUserId());
	if (NULL == challenge_user)
	{
		return;
	}

	if (!is_get_top)
	{
		challenge_user->OnGetOpponentDetailInfo();
	}
	else
	{
		Protocol::SCChallengeFieldOpponentInfo cfoi;
		cfoi.opponent_count = 0;

		int TOP_USER_NUM = 5;
		for (int i = 0; i < TOP_USER_NUM && cfoi.opponent_count < CHALLENGE_FIELD_OPPONENT_MAX; ++ i)
		{
			ChallengeUser *top_user = this->GetChallengeUserByPos(i);
			if (NULL == top_user)
			{
				continue;
			}

			Protocol::SCChallengeFieldOpponentInfo::OpponentInfo &opponent_info = cfoi.opponent_info_list[cfoi.opponent_count];
			const ChallengeParam &opponent_param = top_user->GetChallengeParam();

			opponent_info.user_id = UidToInt(top_user->GetUserID());
			top_user->GetName(opponent_info.name);
			opponent_info.prof = opponent_param.prof;
			opponent_info.sex = opponent_param.sex;
			opponent_info.camp = opponent_param.camp;
			opponent_info.capability = opponent_param.capability;

			opponent_info.appearance = opponent_param.appearance;

			++ cfoi.opponent_count;
		}

		int send_len = sizeof(cfoi) - (CHALLENGE_FIELD_OPPONENT_MAX - cfoi.opponent_count) * sizeof(cfoi.opponent_info_list[0]);
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&cfoi, send_len);
	}
}

void ChallengeField::OnChallengeFieldBuyBuff(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	ChallengeUser *challenge_user = this->GetChallengeUser(role->GetUserId());
	if (NULL == challenge_user)
	{
		return;
	}

	if (role->GetSublock()->CheckHasLock())
	{
		return;
	}

	if (role->GetKnapsack()->IsLock())
	{
		role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	const ChallengeFieldOtherConfig &other_cfg = LOGIC_CONFIG->GetChallengeFieldCfg().GetOtherCfg();
	if (challenge_user->GetBuyBuffTimes() >= other_cfg.buy_buff_times_max)
	{
		role->NoticeNum(errornum::EN_CHALLENGE_FIELD_BUFF_TIMES_LIMIT);
		return;
	}

	if (!role->GetKnapsack()->GetMoney()->UseGold(other_cfg.buy_buff_gold, "ChallengeFieldBuyBuff"))
	{
		role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	challenge_user->AddBuyBuffTimes(1);

	gamelog::g_log_challengefield.printf(LL_INFO, "BuyBuff:: user[%d %s], use_gold[%d], buy_buff_times[%d]",
		role->GetUID(), role->GetName(), other_cfg.buy_buff_gold, challenge_user->GetBuyBuffTimes());
}

ChallengeParam ChallengeField::ConstructChallengeParam(Role *role)
{
	ChallengeParam param;

	if (NULL != role)
	{
		param.plat_type = LocalConfig::Instance().GetPlatType();
		param.role_id = role->GetUID();
		role->GetName(param.role_name);
		param.avatar = role->GetAvatar();
		param.sex = role->GetSex();
		param.prof = role->GetProf();
		param.camp = role->GetCamp();
		param.level = role->GetLevel();
		param.capability = role->GetCapability()->GetTotalCapability();

		param.max_hp = role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP);
		param.gongji = role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI);
		param.fangyu = role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU);
		param.mingzhong = role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG);
		param.shanbi = role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI);
		param.baoji = role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI);
		param.jianren = role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN);
		param.move_speed = role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_MOVE_SPEED);
		param.fujiashanghai = role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_FUJIA_SHANGHAI);
		param.dikangshanghai = role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_DIKANG_SHANGHAI);
		
		param.jingzhun_per = role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_JINGZHUN);
		param.baoji_per = role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_BAOJI);
		param.kangbao_per = role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_KANGBAO);
		param.pofang_per = role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_POFANG);
		param.mianshang_per = role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_MIANSHANG);
		param.constant_zengshang = role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_CONSTANT_ZENGSHANG);
		param.constant_mianshang = role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_CONSTANT_MIANSHANG);

		param.vip_level = static_cast<char>(role->GetVip()->GetVipLevel());

		param.guild_post = role->GetGuildPost();
		param.guild_id = role->GetGuildID();
		role->GetGuildName(param.guild_name);

		param.appearance = role->GetAppearance();
		param.avatar_timestamp = role->GetAvatarTimeStamp();

		{
			// 技能信息
			SkillListParam skill_list_param;
			role->GetSkillManager()->GetSkillList(&skill_list_param);

			for (int i = 0; i < skill_list_param.count && i < SkillListParam::MAX_SKILL_NUM; ++ i)
			{
				param.skill_list[i].skill_id = skill_list_param.skill_list[i].skill_id;
				param.skill_list[i].level = skill_list_param.skill_list[i].level;
			}
		}
	}

	return param;
}

void ChallengeField::RandOpponentHelper(UserID user_id)
{
	if (INVALID_USER_ID == user_id)
	{
		return;
	}

	const static int SECTION_RANK_POS_START_NUM = 20;

	ChallengeUser *challenge_user = this->GetChallengeUser(user_id);
	if (NULL != challenge_user)
	{
		ChallengeFieldOpponentInfo opponent_userid_list[CHALLENGE_FIELD_OPPONENT_MAX];

		int challenge_user_pos = challenge_user->GetRankPos();

		if (challenge_user_pos < CHALLENGE_FIELD_OPPONENT_MAX)
		{
			int opponent_count = 0;
			for (int i = 0; i < m_rankuser_num && opponent_count < CHALLENGE_FIELD_OPPONENT_MAX; ++i)
			{
				if (NULL != m_rankuser_list[i] && m_rankuser_list[i]->GetUserID() != user_id)
				{
					opponent_userid_list[opponent_count].user_id = m_rankuser_list[i]->GetUserID();
					opponent_userid_list[opponent_count].rank_pos = i;
					++opponent_count;
				}

			}
		}
		else
		{
			// 先算出一个排名比玩家靠后1到5名的弱对手
			int weak_opponent_rank_pos = -1;
			{
				if (challenge_user->GetRankPos() < (int)m_rankpos_map.size() - 1)
				{
					const static int RANK_POS_RAND_MAX_INTERVAL = 5;

					int rand_interval = (int)m_rankpos_map.size() - 1 - challenge_user->GetRankPos();
					if (rand_interval > RANK_POS_RAND_MAX_INTERVAL)
					{
						rand_interval = RANK_POS_RAND_MAX_INTERVAL;
					}

					if (rand_interval > 0)
					{
						int rand_value = 1 + rand() % rand_interval;

						weak_opponent_rank_pos = challenge_user->GetRankPos() + rand_value;
					}
				}
			}

			if (challenge_user_pos < SECTION_RANK_POS_START_NUM) // 如果玩家排名大于等于7名且小于20名
			{
				UNSTD_STATIC_CHECK(SECTION_RANK_POS_START_NUM > CHALLENGE_FIELD_OPPONENT_MAX + 1);

				int opponent_count = 0;
				for (int i = challenge_user_pos - 1; i >= 0 && opponent_count < CHALLENGE_FIELD_OPPONENT_MAX; --i)
				{
					if (NULL != m_rankuser_list[i])
					{
						opponent_userid_list[opponent_count].user_id = m_rankuser_list[i]->GetUserID();
						opponent_userid_list[opponent_count].rank_pos = i;
						++opponent_count;
					}
				}

				// 设置弱对手
				if (weak_opponent_rank_pos >= 0 && weak_opponent_rank_pos < m_rankuser_num)
				{
					ChallengeUser *weak_user = m_rankuser_list[weak_opponent_rank_pos];
					if (NULL != weak_user)
					{
						opponent_userid_list[CHALLENGE_FIELD_OPPONENT_MAX - 1].user_id = weak_user->GetUserID();
						opponent_userid_list[CHALLENGE_FIELD_OPPONENT_MAX - 1].rank_pos = weak_user->GetRankPos();
					}
				}
			}
			else													// 如果玩家排名大于等于20名
			{
				int opponent_count = 0;								// 已经确定的对手数量

																	// 设置弱对手
				bool set_weak_opponent_succ = false;
				{
					if (weak_opponent_rank_pos >= 0 && weak_opponent_rank_pos < m_rankuser_num)
					{
						ChallengeUser *weak_user = m_rankuser_list[weak_opponent_rank_pos];
						if (NULL != weak_user)
						{
							opponent_userid_list[0].user_id = weak_user->GetUserID();
							opponent_userid_list[0].rank_pos = weak_user->GetRankPos();
							opponent_count = 1;

							set_weak_opponent_succ = true;
						}
					}
				}

				static int rank_pos_section_list[] = { SECTION_RANK_POS_START_NUM, 100, 200, 500, CHALLENGE_FIELD_MAX_USER };
				int rank_pos_section_count = static_cast<int>(sizeof(rank_pos_section_list) / sizeof(rank_pos_section_list[0]));

				int suitable_section_idx = -1;
				{
					for (int i = rank_pos_section_count - 1; i >= 0; --i)
					{
						if (challenge_user_pos >= rank_pos_section_list[i])
						{
							suitable_section_idx = i;
							break;
						}
					}
					if (suitable_section_idx < 0 || suitable_section_idx >= rank_pos_section_count)
					{
						return;
					}
				}

				UNSTD_STATIC_CHECK((SECTION_RANK_POS_START_NUM - SECTION_RANK_POS_START_NUM * 0.7) >= CHALLENGE_FIELD_OPPONENT_MAX);
				UNSTD_STATIC_CHECK(CHALLENGE_FIELD_OPPONENT_MAX >= 2);

				int suitable_section_rank_pos = rank_pos_section_list[suitable_section_idx];
				int start_rank_pos = static_cast<int>(suitable_section_rank_pos * 0.7);

				int rank_pos_interval_count = CHALLENGE_FIELD_OPPONENT_MAX - 1;
				{
					if (!set_weak_opponent_succ)
					{
						rank_pos_interval_count = CHALLENGE_FIELD_OPPONENT_MAX;
					}

					if (rank_pos_interval_count <= 0)
					{
						return;
					}
				}

				int rank_pos_interval = (challenge_user_pos - start_rank_pos) / rank_pos_interval_count;
				if (rank_pos_interval <= 0)
				{
					return;
				}

				for (int i = 0; i < rank_pos_interval_count && opponent_count < CHALLENGE_FIELD_OPPONENT_MAX; ++i)
				{
					int rand_value = rand() % rank_pos_interval;
					int result_rank_pos = start_rank_pos + (rank_pos_interval * i + rand_value);

					ChallengeUser *challenge_user = m_rankuser_list[result_rank_pos];
					if (NULL != challenge_user)
					{
						opponent_userid_list[opponent_count].user_id = challenge_user->GetUserID();
						opponent_userid_list[opponent_count].rank_pos = challenge_user->GetRankPos();
						++opponent_count;
					}
				}

				{
					// 如果随机没有随到强大的对手，就再计算出一个强大的对手
					bool has_powerful_opponent = false;
					{
						for (int i = 0; i < opponent_count; ++i)
						{
							if (opponent_userid_list[opponent_count].rank_pos < suitable_section_rank_pos)
							{
								has_powerful_opponent = true;
								break;
							}
						}
					}

					if (!has_powerful_opponent)
					{
						if (start_rank_pos - suitable_section_rank_pos > 0)
						{
							int rand_value = rand() % (start_rank_pos - suitable_section_rank_pos);
							int result_pos = start_rank_pos + rand_value;

							ChallengeUser *opponent_user = m_rankuser_list[result_pos];
							if (NULL != opponent_user)
							{
								UNSTD_STATIC_CHECK(CHALLENGE_FIELD_OPPONENT_MAX >= 2);

								if (set_weak_opponent_succ)
								{
									opponent_userid_list[1].user_id = opponent_user->GetUserID();
									opponent_userid_list[1].rank_pos = opponent_user->GetRankPos();
								}
								else
								{
									opponent_userid_list[0].user_id = opponent_user->GetUserID();
									opponent_userid_list[0].rank_pos = opponent_user->GetRankPos();
								}
							}
						}
					}
				}
			}
		}

		challenge_user->ResetOpponentUserList(opponent_userid_list);
	}
}

void ChallengeField::OnRankPosChange(UserID user_id, int rank_pos)
{
	if (0 == rank_pos)
	{
		WorldStatus::Instance().SetChallengeFieldKingUserId(UidToInt(user_id)); // 设置最强挑战者
	}

	if (rank_pos >= 0 && rank_pos < CHALLENGE_FIELD_TOP_RANKER_ITEM_NUM)
	{
		ChallengeUser *challenge_user = this->GetChallengeUser(user_id);
		if (NULL != challenge_user)
		{
			Protocol::SCChallengeFieldRankInfo::RankItem &rank_item = m_msg_rank_info.rank_list[rank_pos];
			rank_item.user_id = UidToInt(user_id);
			rank_item.capability = challenge_user->GetCapability();
			challenge_user->GetName(rank_item.user_name);
			rank_item.sex = challenge_user->GetSex();
			rank_item.is_robot = challenge_user->IsRobot() ? 1 : 0;
			rank_item.prof = challenge_user->GetProf();
			rank_item.role_level = challenge_user->GetLevel();
			rank_item.appearance = challenge_user->GetChallengeParam().appearance;
		}
	}
}

void ChallengeField::CheckGiveLuckyReward(time_t now_second)
{
// 	if (now_second < m_last_check_give_lucky_reward_timestamp + 2)
// 	{
// 		return;
// 	}
// 
// 	m_last_check_give_lucky_reward_timestamp = now_second;
// 
// 	if (0 == m_challenge_field_data.is_luckyreward_gived && static_cast<unsigned int>(now_second) >= m_challenge_field_data.next_give_luckyreward_timestamp)
// 	{
// 		m_challenge_field_data.is_luckyreward_gived = 1;
// 
// 		// 幸运奖励
// 		{
// 			int reward_factor = 1;
// 			if (ActivityShadow::Instance().IsSpecialActivityOpen(SPECIAL_ACTIVITY_TYPE_CLOSEDBETA)) // 封测期间奖励翻倍
// 			{
// 				reward_factor *= CLOSE_BETA_CHALLENGE_FIELD_REWARD_TIMES;
// 			}
// 
// 			if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DOUFA_KUANGHUAN))
// 			{
// 				reward_factor *= RAND_ACTIVITY_DOUFA_KUANGHUAN_REWARD_TIMES;
// 			}
// 
// 			for (int i = 0; i < CHALLENGE_FIELD_LUCK_RANK_POS_MAX_COUNT; ++ i)
// 			{
// 				ChallengeFieldDataParam::LuckyUserItem &lucky_user_item = m_challenge_field_data.lucky_user_list[i];
// 				lucky_user_item.Reset();
// 
// 				int rank_pos = m_challenge_field_data.luck_rank_pos_list[i];
// 
// 				lucky_user_item.rank_pos = rank_pos;
// 
// 				if (rank_pos < 0 && rank_pos >= m_rankuser_num)
// 				{
// 					continue;
// 				}
// 
// 				ChallengeUser *lucky_user = m_rankuser_list[rank_pos];
// 				if (NULL == lucky_user)
// 				{
// 					continue;
// 				}
// 
// 				if (lucky_user->GetRankPos() != rank_pos)
// 				{
// 					continue;
// 				}
// 
// 				const ChallengeFieldLuckRewardConfig::ConfigItem *reward_cfg = LOGIC_CONFIG->GetChallengeFieldCfg().GetLuckyRewardCfg(i);
// 				if (NULL == reward_cfg)
// 				{
// 					continue;
// 				}
// 
// 				// 发邮件
// 				static MailContentParam contentparam; contentparam.Reset();
// 				int reward_shengwang = reward_cfg->reward_shengwang * reward_factor;
// 
// 				contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_SHENGWANG] = reward_shengwang;
// 
// 				int l1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_challenge_field_lucky_reward_subject);
// 				int l2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_challenge_field_lucky_reward_content);
// 
// 				if (l1 > 0 && l2 > 0)
// 				{
// 					MailRoute::MailToUser(lucky_user->GetUserID(), SYSTEM_MAIL_REASON_INVALID,contentparam);
// 
// 					gamelog::g_log_challengefield.printf(LL_INFO, "CheckGiveLuckyReward::index[%d], user[%d, %s] pos[%d] add_shengwang[%d]", 
// 						i, UidToInt(lucky_user->GetUserID()), lucky_user->GetName(), rank_pos, reward_shengwang);
// 				}
// 
// 				{
// 					lucky_user_item.rank_pos = rank_pos;
// 					lucky_user_item.user_id = UidToInt(lucky_user->GetUserID());
// 					lucky_user->GetName(lucky_user_item.user_name);
// 				}
// 			}
// 		}
// 	}
// 
// 	if (0 != m_challenge_field_data.is_luckyreward_gived)
// 	{
// 		int next_give_rank_reward_interval = EngineAdapter::Instance().NextDayInterval(CHALLENGE_FIELD_GIVE_RANK_REWARD_HOUR, 0, 0);
// 		if (next_give_rank_reward_interval < 12 * 60 * 60) // 容错，这样允许把发奖时间往后调整（12小时以内）,且不会一天发2次奖励
// 		{
// 			next_give_rank_reward_interval += 24 * 60 * 60;
// 		}
// 
// 		m_challenge_field_data.next_give_luckyreward_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time() + next_give_rank_reward_interval);
// 		m_challenge_field_data.is_luckyreward_gived = 0;
// 		this->GenrateLuckyRankPos();
// 	}
}

void ChallengeField::CheckGiveRankReward(time_t now_second)
{
	if (now_second < m_last_check_give_rank_reward_timestamp + 2)
	{
		return;
	}

	m_last_check_give_rank_reward_timestamp = now_second;

	if (0 == m_challenge_field_data.is_rankreward_gived && 
		static_cast<unsigned int>(now_second) >= m_challenge_field_data.next_give_rankreward_timestamp)
	{
		m_challenge_field_data.is_rankreward_gived = 1;

		// 排行奖励
		{
			int rank_reward_cfgcount = LOGIC_CONFIG->GetChallengeFieldCfg().GetRankRewardCfgCount();

			// 结算清0
			memset(m_challenge_field_data.reward_rank_uid_list, 0, sizeof(m_challenge_field_data.reward_rank_uid_list));

			for (int i = 0; i < rank_reward_cfgcount; ++ i)
			{
				const ChallengeFieldRankRewardConfig::ConfigItem *reward_cfg = LOGIC_CONFIG->GetChallengeFieldCfg().GetRankRewardCfg(i);
				if (NULL == reward_cfg)
				{
					continue;
				}

				for (int rank_pos = reward_cfg->min_rank_pos; rank_pos <= reward_cfg->max_rank_pos && 
					rank_pos < (int)m_rankpos_map.size() && rank_pos < m_rankuser_num; ++ rank_pos)
				{
					ChallengeUser *challenge_user = m_rankuser_list[rank_pos];
					if (NULL == challenge_user)
					{
						continue;
					}

					if (challenge_user->GetRankPos() != rank_pos)
					{
						continue;
					}

					{
						// 在发放奖励之前 因为有个规则 三个奖励没领取 就会 continue
						UserID rank_user_id = challenge_user->GetUserID();

						// 记录结算排名玩家uid，发送称号和羽翼 避免重复发放
						if ((CHALLENGE_FIELD_RECORD_RANK_POS_MAX_COUNT > rank_pos) && (0 <= rank_pos) && 
							(0 == m_challenge_field_data.reward_rank_uid_list[rank_pos]))
						{
							m_challenge_field_data.reward_rank_uid_list[rank_pos] = UidToInt(rank_user_id);

							Role *role = World::GetInstWorld()->GetSceneManager()->GetRole(challenge_user->GetUserID());
							if (NULL != role)
							{
								role->GetTitleManager()->OnChallengeFieldRankInfo(rank_pos, SYNC_REASON_RANK);
								role->GetWing()->OnChallengeFieldRankInfo(rank_pos);
							}
						}

					}

					if (challenge_user->GetRewardDay() >= LOGIC_CONFIG->GetChallengeFieldCfg().GetOtherCfg().rank_reward_count)
					{
						continue;
					}

					challenge_user->AddRewradDay(1);

					if (reward_cfg->reward_guanghui > 0)
					{
						int reward_guanghui = static_cast<int>(reward_cfg->reward_guanghui * 1.0 * m_challenge_field_data.rankreward_percent / 100);
						challenge_user->AddGuangHui(reward_guanghui, "RankReward");
					}

					for (int k = 0; k < MAX_ATTACHMENT_ITEM_NUM; k++)
					{
						challenge_user->AddRewardItem(reward_cfg->reward_item_list[k].item_id, reward_cfg->reward_item_list[k].num, reward_cfg->reward_item_list[k].is_bind);
					}

				}
			}
		}

		{
			// 发传闻
			if (!m_rankpos_map.empty())
			{
				int rank_count = 0;
				int all_name_len = 0;
				char all_name_str[512] = {0};

				for (int i = 0; i < (int)m_rankpos_map.size() && rank_count < 3; ++ i)
				{
					ChallengeUser *challenge_user = m_rankuser_list[i];
					if (NULL == challenge_user)
					{
						continue;
					}

					if (challenge_user->IsRobot())
					{
						continue;
					}

					char member_name_str[64] = {0};

					int namelen = SNPRINTF(member_name_str, sizeof(member_name_str), "{r;%d;%s;%d} ", UidToInt(challenge_user->GetUserID()), challenge_user->GetName(), (int)challenge_user->GetCamp());
					if (namelen > 0 && all_name_len + namelen < (int)sizeof(all_name_str))
					{
						STRNCPY(all_name_str + all_name_len, member_name_str, sizeof(all_name_str) - all_name_len);
						all_name_len += namelen;
					}

					++ rank_count;
				}

				all_name_str[sizeof(all_name_str) - 1] = '\0';

				if (rank_count > 0)
				{
					int len = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_challenge_field_rank_pos_notice, all_name_str);
					if (len > 0) 
					{
						World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, len, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
					}
				}
			}
		}
	}

	if (0 != m_challenge_field_data.is_rankreward_gived)
	{
		// 计算下一次发奖时间
		m_challenge_field_data.is_rankreward_gived = 0;

		int reward_percent = 0;
		m_challenge_field_data.next_give_rankreward_timestamp = LOGIC_CONFIG->GetChallengeFieldCfg().CalNextRankRewadTime(&reward_percent);
		m_challenge_field_data.rankreward_percent = reward_percent;
	}
}

void ChallengeField::GenrateLuckyRankPos()
{
	{
		// 产生幸运排名, rank_pos_section数组的内容表示排名分段，这些排名必须是递增的
		UNSTD_STATIC_CHECK(10 == CHALLENGE_FIELD_LUCK_RANK_POS_MAX_COUNT);

		static int rank_pos_section[CHALLENGE_FIELD_LUCK_RANK_POS_MAX_COUNT + 1] = {10, 20, 30, 50, 70, 100, 150, 200, 250, 300, 400};

		for (int i = 0; i < CHALLENGE_FIELD_LUCK_RANK_POS_MAX_COUNT; ++ i)
		{
			int rank_pos_interval = rank_pos_section[i + 1] - rank_pos_section[i];
			if (rank_pos_interval > 0)
			{
				int rand_value = rand() % rank_pos_interval;
				int result_pos = rank_pos_section[i] + rand_value;
				m_challenge_field_data.luck_rank_pos_list[i] = result_pos;

				gamelog::g_log_challengefield.printf(LL_INFO, "GenrateLuckyRankPos::index[%d], pos[%d]", i, result_pos);
			}
		}
	}
}

int ChallengeField::GetRoleRewardRankPos(int uid)
{
	for(int rank_pos = 0; rank_pos < CHALLENGE_FIELD_RECORD_RANK_POS_MAX_COUNT; ++rank_pos)
	{
		if(uid == m_challenge_field_data.reward_rank_uid_list[rank_pos] && (0 != m_challenge_field_data.reward_rank_uid_list[rank_pos]))
		{
			return rank_pos;
		}
	}

	return 9999;
}