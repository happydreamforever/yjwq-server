#ifndef __DROP_LOG_HPP__
#define __DROP_LOG_HPP__

#include <map>
#include <deque>

class Role;

class DropLogManager
{
	using LogItemDeque = std::deque<DropLogItem>;

public:
	DropLogManager();
	~DropLogManager();

	static DropLogManager & Instance();

	void AddLog(int uid, const GameName role_name, int monster_id, ItemID item_id, int item_num, int scene_id);
	void SendLog(Role *role);

	void Init(const DropLogListParam &param);
	void GetInitParam(DropLogListParam *param);

protected:

	LogItemDeque m_log_deque;			// 日志列表

};

#endif  // __DROP_LOG_HPP__