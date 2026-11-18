#ifndef __DROP_LOG_DEF_HPP__
#define __DROP_LOG_DEF_HPP__

#include "engineadapter.h"

static const int DROP_LOG_NUM_MAX = 50;

struct DropLogItem
{
	DropLogItem() : uid(0), monster_id(0), item_id(0), item_num(0), timestamp(0), scene_id(0)
	{}

	DropLogItem(int log_uid, const GameName log_name, int log_monster_id, ItemID log_item_id, int log_item_num, int log_scene_id) :
		uid(log_uid), monster_id(log_monster_id), item_id(log_item_id), item_num(log_item_num), scene_id(log_scene_id)
	{
		strcpy(role_name, log_name);
		timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	};

	void Reset()
	{
		uid = 0;
		memset(role_name, 0, sizeof(role_name));
		monster_id = 0;
		item_id = 0;
		item_num = 0;
		timestamp = 0;
		scene_id = 0;
	}

	int uid = 0;
	GameName role_name = { 0 };
	int monster_id = 0;
	ItemID item_id = 0;
	short item_num = 0;
	unsigned int timestamp = 0;
	int scene_id = 0;
};

struct DropLogListParam
{
	DropLogListParam() : log_count(0)
	{
	}

	void Reset()
	{
		for (auto &item : item_list)
		{
			item.Reset();
		}
	}

	int log_count;
	DropLogItem item_list[DROP_LOG_NUM_MAX];
};

#endif