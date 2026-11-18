#include "droplogmanager.hpp"

DropLogManager::DropLogManager()
{
}

DropLogManager::~DropLogManager()
{
}

DropLogManager & DropLogManager::Instance()
{
	static DropLogManager manager;
	return manager;
}

void DropLogManager::AddLog(int uid, const GameName role_name, int monster_id, ItemID item_id, int item_num, int scene_id)
{
	if (m_log_deque.size() >= DROP_LOG_NUM_MAX)
	{
		m_log_deque.pop_front();
		m_log_deque.emplace_back(uid, role_name, monster_id, item_id, item_num, scene_id);
	}
	else
	{
		m_log_deque.emplace_back(uid, role_name, monster_id, item_id, item_num, scene_id);
	}
}

void DropLogManager::SendLog(Role * role)
{
	if (nullptr == role)
	{
		return;
	}

	static Protocol::SCDropLogRet msg;
	msg.count = 0;

	for (auto &log_item : m_log_deque)
	{
		if (msg.count >= DROP_LOG_NUM_MAX)
		{
			break;
		}
		msg.log_item[msg.count++] = log_item;
	}

	SEND_TO_ROLE(role, msg);
}

void DropLogManager::Init(const DropLogListParam &param)
{
	m_log_deque.clear();

	for (int idx = 0; idx < param.log_count && idx < DROP_LOG_NUM_MAX; ++idx)
	{
		m_log_deque.push_back(param.item_list[idx]);
	}
}

void DropLogManager::GetInitParam(DropLogListParam *param)
{
	if (nullptr == param)
	{
		return;
	}

	param->log_count = 0;

	for (auto &item : m_log_deque)
	{
		if (param->log_count >= DROP_LOG_NUM_MAX)
		{
			break;
		}
		param->item_list[param->log_count++] = item;
	}
}

