#include "roleonlinecachemanager.hpp"
#include "gamecommon.h"
#include "gameworld/gameworld/engineadapter.h"
#include "gameworld/gameworld/obj/character/role.h"

RoleOnlineCacheManager& RoleOnlineCacheManager::Instance()
{
	static RoleOnlineCacheManager inst;
	return inst;
}

void RoleOnlineCacheManager::Update(unsigned long interval, time_t now_second)
{
	for (auto it = m_delay_remove_uid_set.begin(); it != m_delay_remove_uid_set.end();)
	{
		auto cache_it = m_online_data_cache.find(*it);
		if (cache_it != m_online_data_cache.end() && now_second >= cache_it->second.remove_timestamp)
		{
			m_online_data_cache.erase(cache_it);

			it = m_delay_remove_uid_set.erase(it);
		}
		else
		{
			++it;
		}
	}
}

void RoleOnlineCacheManager::OnRoleLogin(Role *role)
{
	auto cache_it = m_online_data_cache.find(role->GetUID());
	if (cache_it != m_online_data_cache.end())
	{
		cache_it->second.Reset();
	}
	else
	{
		RoleOnlineCacheData online_data;

		m_online_data_cache.emplace(std::make_pair(role->GetUID(), online_data));
	}
}

void RoleOnlineCacheManager::OnRoleLogout(Role *role)
{
	auto it = m_online_data_cache.find(role->GetUID());
	if (it != m_online_data_cache.end())
	{
		m_delay_remove_uid_set.insert(role->GetUID());
		it->second.remove_timestamp = EngineAdapter::Instance().Time() + 5 * SECOND_PER_MIN;			// 5·ÖÖÓÖ®ºóÉ¾³ý
	}
}

void RoleOnlineCacheManager::PushGetGoldTask(int uid, int gold_num, int reason)
{
	if (uid > 0)
	{
		RoleOnlineCacheData &online_data = m_online_data_cache[uid];

		RoleOnlineCacheData::GetGoldData gold_data;
		gold_data.get_gold = gold_num;
		gold_data.reason = reason;

		online_data.money_get_gold_data_queue.emplace(gold_data);
	}
}

bool RoleOnlineCacheManager::PopGetGoldTask(int uid, int *gold, int *reason)
{
	if (nullptr == gold || nullptr == reason)
	{
		return false;
	}

	auto it = m_online_data_cache.find(uid);
	if (it == m_online_data_cache.end())
	{
		return false;
	}

	RoleOnlineCacheData &online_data = it->second;

	if (!online_data.money_get_gold_data_queue.empty())
	{
		RoleOnlineCacheData::GetGoldData &get_gold_data = online_data.money_get_gold_data_queue.front();

		*gold = get_gold_data.get_gold;
		*reason = get_gold_data.reason;

		online_data.money_get_gold_data_queue.pop();

		return true;
	}

	return false;
}