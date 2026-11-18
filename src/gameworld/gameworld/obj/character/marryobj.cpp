#include "marryobj.hpp"
#include "engineadapter.h"
#include "internalcomm.h"
#include "gamecommon.h"
#include "scene/scene.h"
#include "scene/marryshadow/marryshadow.h"
#include "servercommon/internalprotocal/gglobalprotocal.h"
#include "config/marryconfig.hpp"
#include "obj/character/role.h"
#include "config/logicconfigmanager.hpp"

MarryObj::MarryObj()
	: Character(OBJ_TYPE_MARRY), m_marry_seq(0), m_last_sync_pos_time(0), m_cur_xunyou_point_index(0), 
	m_last_dir(0.0f), m_last_dir_ditance(0.0f)
{

}

MarryObj::~MarryObj()
{

}

void MarryObj::Init(int marry_seq)
{
	m_marry_seq = marry_seq;

	int MARRY_XUNYOU_MARRYOBJ_SPEED = LOGIC_CONFIG->GetMarryConfig().GetMarryXunyouMarryobjSpeed();

	CharIntAttrs int_attribute;
	int_attribute.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HP] = 1;
	int_attribute.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP] = 1;
	int_attribute.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MOVE_SPEED] = MARRY_XUNYOU_MARRYOBJ_SPEED;

	SkillListParam skill_param; skill_param.count = 0;

	Character::Init(int_attribute, skill_param); 
}

void MarryObj::Update(unsigned long interval, time_t now_second, unsigned int now_dayid)
{
	Character::Update(interval, now_second, now_dayid);

	if (this->IsFirstMarryobj())
	{
		if (MARRY_STATUS_BAI_TIAN_DI_ZHUN_BEI <= MarryShadow::Instance().GetMarryStatus() ||
			MarryShadow::Instance().GetMarryStatus() <= MARRY_STATUS_XUN_YOU)
		{
			if (now_second >= m_last_sync_pos_time + 5)
			{
				m_last_sync_pos_time = now_second;

				this->SyncPosToGlobal();
			}
		}
	}
	else
	{
		if (MARRY_STATUS_XUN_YOU == MarryShadow::Instance().GetMarryStatus())
		{
			if (this->IsStatic() && Dir_S == m_last_dir)
			{
				if (m_cur_xunyou_point_index < LOGIC_CONFIG->GetMarryConfig().GetMarryXunyouPointCount())
				{
					Posi deltaP = LOGIC_CONFIG->GetMarryConfig().GetMarryXunyouPointPos(m_cur_xunyou_point_index) - this->GetPos();
					Scalar distance = 0;
					Dir dir = gamecommon::GetMoveDir(deltaP, &distance);
					this->SetDir(dir, distance);

					++ m_cur_xunyou_point_index;
				}
			}
		}
	}
}

void MarryObj::OnFirstMarryobjMove()
{
	if (this->IsFirstMarryobj()) return;
	
	if (Dir_S != m_last_dir)
	{
		this->SetDir(m_last_dir, m_last_dir_ditance);
		m_last_dir = Dir_S;
		m_last_dir_ditance = 0.0f;
	}
}

void MarryObj::OnFirstMarryobjMoveStop()
{
	if (this->IsFirstMarryobj()) return;

	m_last_dir = m_dir;
	m_last_dir_ditance = m_dir_distance;
	this->ActionStop();
}

void MarryObj::SyncPosToGlobal()
{
	/*static gglobalprotocal::MarryobjSyncPosToGlobal msptg;
	msptg.pos_x = m_posi.x;
	msptg.pos_y = m_posi.y;
	InternalComm::Instance().NetSend(InternalComm::Instance().m_golbal_server_id, (const char *)&msptg, sizeof(msptg));*/
}
