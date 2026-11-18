#pragma once
#ifndef __ROLE_ONLINE_CACHE_DEF_HPP__
#define __ROLE_ONLINE_CACHE_DEF_HPP__
#include <queue>

// 不保存数据

struct RoleOnlineCacheData
{
	struct GetGoldData
	{
		GetGoldData() : get_gold(0), reason(0)
		{
		}

		int get_gold;
		int reason;
	};

	RoleOnlineCacheData()
	{

	}

	void Reset()
	{
		remove_timestamp = 0;

		std::queue<GetGoldData> empty_queue;
		money_get_gold_data_queue.swap(empty_queue);
	}

	time_t remove_timestamp;
	std::queue<GetGoldData> money_get_gold_data_queue;				// 钱包请求提取元宝列表
};

#endif