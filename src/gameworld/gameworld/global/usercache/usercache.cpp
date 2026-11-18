#include "obj/character/role.h"
#include "servercommon/commondata.hpp"
#include "global/team/teammanager.hpp"
#include "world.h"
#include "usercache.hpp"
#include "gamelog.h"
#include "common/bintohex.h"
#include "friend/friendmanager.h"
#include "servercommon/struct/friendparam.h"
#include "servercommon/struct/enemyparam.h"
#include "friend/teaminfo.hpp"
#include "protocal/msgrole.h"
#include "global/team/team.hpp"
#include "servercommon/serverconfig/crossconfig.hpp"
#include "servercommon/serverconfig/localconfig.hpp"
#include "servercommon/rolecrossdef.hpp"

UserCacheManager::UserCacheManager()
{

}

UserCacheManager::~UserCacheManager()
{

}

UserCacheManager & UserCacheManager::Instance()
{
	static UserCacheManager ws;
	return ws;
}

bool UserCacheManager::LoadAllUser(TMysqlStatement &stMysqlStatement)
{
	char szErrMsg[512];
	int iRet = 0;

	int iErrno;
	stMysqlStatement.iQueryType = SQL_TYPE_SELECT;
	strncpy(stMysqlStatement.szSQLString, 
		"SELECT `role_id`, `role_name`, `sex`, `prof`, `camp`, `level`, `vip_type`, `capability`, `avatar_timestamp`, `common_data`, `role_cross_data`, `lover_uid` FROM `role_attr_detail` WHERE `role_id` > 0",
		sizeof(stMysqlStatement.szSQLString) - 1);
	
	iRet = CMysqlUtility::ExecSelect(&stMysqlStatement, &iErrno, szErrMsg);
	if(0 != iRet)
	{
		CMysqlUtility::FreeResult(&stMysqlStatement);

		gamelog::g_log_world.printf(LL_MAINTANCE, "UserCacheManager::LoadAllUser select failed with :%d errmsg:%s",
			iErrno, szErrMsg);

		return false;
	}

	int iFetchRows = stMysqlStatement.iResNum;

	enum field
	{
		field_uid = 0,
		field_name,
		field_sex,
		field_prof,
		field_camp,
		field_level,
		field_viplevel,
		field_capability,
		field_avatar_timestamp,
		field_common_data,
		field_role_cross_data,
		field_lover_id,
	};

	for (int i = 0; i < iFetchRows; ++i)
	{
		iRet = CMysqlUtility::FetchRow(&stMysqlStatement, szErrMsg);
		if(0 != iRet)
		{
			gamelog::g_log_world.printf(LL_MAINTANCE, "UserCacheManager::LoadAllUser when fetched data has error :%s,index:%d",
				szErrMsg, i);

			break;
		}

		UserCacheNode user_node;

		if(stMysqlStatement.stRow[field_uid])
		{
			user_node.uid = atoi(stMysqlStatement.stRow[field_uid]);
		}

		if(stMysqlStatement.stRow[field_name] && stMysqlStatement.alFieldsLength[field_name] > 0)
		{
			const char* user_name = stMysqlStatement.stRow[field_name];
			SNPRINTF(user_node.user_name, sizeof(user_node.user_name) - 1, "%s", user_name);
		}

		if(stMysqlStatement.stRow[field_sex])
		{
			user_node.sex = (char)atoi(stMysqlStatement.stRow[field_sex]);
		}

		if(stMysqlStatement.stRow[field_prof])
		{
			user_node.prof = (char)atoi(stMysqlStatement.stRow[field_prof]);
		}

		if(stMysqlStatement.stRow[field_camp])
		{
			user_node.camp = (char)atoi(stMysqlStatement.stRow[field_camp]);
		}

		if(stMysqlStatement.stRow[field_level])
		{
			user_node.level = atoi(stMysqlStatement.stRow[field_level]);
		}

		if(stMysqlStatement.stRow[field_viplevel])
		{
			user_node.vip_level = (char)atoi(stMysqlStatement.stRow[field_viplevel]);
		}

		if(stMysqlStatement.stRow[field_capability])
		{
			user_node.capability = atoi(stMysqlStatement.stRow[field_capability]);
		}

		if(stMysqlStatement.stRow[field_avatar_timestamp])
		{
			#ifdef _WIN32
				sscanf(stMysqlStatement.stRow[field_avatar_timestamp], "%lld", &user_node.avatar_timestamp);
			#else	
				user_node.avatar_timestamp = atoll(stMysqlStatement.stRow[field_avatar_timestamp]);
			#endif
		}

		if (stMysqlStatement.stRow[field_common_data] && stMysqlStatement.alFieldsLength[field_common_data] > 0)
		{
			unsigned long field_len = stMysqlStatement.alFieldsLength[field_common_data];
			if (field_len > sizeof(CommonDataParam) * 2)
			{
				return false;
			}

			static CommonDataParam common_data_param; common_data_param.Reset();
			HexToBin(stMysqlStatement.stRow[field_common_data], field_len, (char *)&common_data_param);
			user_node.lover_id = common_data_param.lover_uid;
			user_node.last_logout_timestamp = common_data_param.last_logout_timestamp;
			user_node.hunjie_item_id = common_data_param.hunjie_item_id;
			user_node.hunjie_star_level = common_data_param.hunjie_star_level;
			user_node.hunyan_buy_fb_join_times = common_data_param.hunyan_buy_fb_join_times;
			user_node.last_buy_hunyan_fb_times_dayid = common_data_param.last_buy_hunyan_fb_times_dayid;
			user_node.shenbing_cur_use_image = common_data_param.shenbing_use_image_id;
			user_node.baojia_cur_use_image = common_data_param.baojia_use_image_id;
			user_node.shizhuang_wuqi = common_data_param.shizhuang_wuqi;
			user_node.shizhuang_body = common_data_param.shizhuang_body;
			user_node.qingyuan_cap = common_data_param.qingyuan_capablity;
			user_node.baby_cap = common_data_param.baby_capability;
			user_node.cur_use_avatar_type = common_data_param.cur_use_avatar_type;
			user_node.little_pet_cap = common_data_param.littlepet_cap;
		}

		if (stMysqlStatement.stRow[field_role_cross_data] && stMysqlStatement.alFieldsLength[field_role_cross_data] > 0)
		{
			unsigned long field_len = stMysqlStatement.alFieldsLength[field_role_cross_data];
			if (field_len > sizeof(RoleCrossParam) * 2)
			{
				return false;
			}

			static RoleCrossParam role_cross_data_param; role_cross_data_param.Reset();
			HexToBin(stMysqlStatement.stRow[field_role_cross_data], field_len, (char *)&role_cross_data_param);
			user_node.uuid = role_cross_data_param.cross_original_uuid;
		}

		if (stMysqlStatement.stRow[field_lover_id])
		{
			//user_node.lover_id = atoi(stMysqlStatement.stRow[field_lover_id]);
		}

		this->UpdateCacheNode(user_node);
		this->UpdateUserNameCache(user_node.user_name, user_node.uuid, false);
	}

	CMysqlUtility::FreeResult(&stMysqlStatement);

	if (0 != iRet)
	{
		return false;
	}

	gamelog::g_log_world.printf(LL_MAINTANCE, "UserCacheManager::LoadAllUser total user count:%d",
		this->CountOfUser());

	return true;
}

UserCacheNode * UserCacheManager::GetUserNodeByUUID(long long uuid, bool trace_nonexist)
{
	std::map<long long, UserCacheNode>::iterator iter = m_user_node_map.find(uuid);
	if (iter != m_user_node_map.end())
	{
		return &(iter->second);
	}

	if (trace_nonexist)
	{
		gamelog::g_log_serious_error.printf(LL_INFO, "UserCache no uuid:%lld", uuid);
	}

	return NULL;
}

UserCacheNode * UserCacheManager::GetUserNode(const UserID &user_id, bool trace_nonexist)
{
	if (CrossConfig::Instance().IsHiddenServer())
	{
		return NULL;
	}

	int plat_type = LocalConfig::Instance().GetPlatType();
	long long unique_uid = UniqueUserIDToLongLong(UniqueUserID(plat_type, user_id));

	std::map<long long, UserCacheNode>::iterator iter = m_user_node_map.find(unique_uid);
	if (iter != m_user_node_map.end())
	{
		return &(iter->second);
	}

	if (trace_nonexist)
	{
		gamelog::g_log_serious_error.printf(LL_INFO, "UserCache no uid:%d", UidToInt(user_id));
	}

	return NULL;
}

UserCacheNode * UserCacheManager::GetUserNode(int uid, bool trace_nonexist)
{
	return this->GetUserNode(IntToUid(uid), trace_nonexist);
}

int UserCacheManager::RandomGetUidList(int *uid_list, int uid_list_len)
{
	if (CrossConfig::Instance().IsHiddenServer())
	{
		return 0;
	}

	if (NULL == uid_list || m_user_node_map.empty())
	{
		return 0;
	}

	std::set<long long> uuid_repeat_checker;

	int random_count = 0, uid_count = 0;
	while (random_count++ < 1000 && uid_count < uid_list_len)
	{
		int rand_index = static_cast<int>(rand() % m_user_node_map.size());

		std::map<long long, UserCacheNode>::iterator it = m_user_node_map.begin();
		std::advance(it, rand_index);

		if (!uuid_repeat_checker.insert(it->first).second) continue;

		UniqueUserID unique_user_id = LongLongToUniqueUserID(it->first);
		uid_list[uid_count++] = UidToInt(unique_user_id.user_id);
	}

	return uid_count;
}

UserCacheNode * UserCacheManager::GetUserNodeByName(std::string user_name, bool *is_online, bool trace_nonexist)
{
	if (NULL == is_online)
	{
		return NULL;
	}

	*is_online = false;

	std::map<std::string, UserStatusNode>::iterator name_uid_it = m_name_uid_map.find(user_name);
	if (name_uid_it != m_name_uid_map.end())
	{
		long long uuid = name_uid_it->second.uuid;
		*is_online = name_uid_it->second.is_online;

		std::map<long long, UserCacheNode>::iterator iter = m_user_node_map.find(uuid);
		if (iter != m_user_node_map.end())
		{
			return &(iter->second);
		}
	}

	if (trace_nonexist)
	{
		gamelog::g_log_serious_error.printf(LL_INFO, "UserCache no name %s", user_name.c_str());
	}

	return NULL;
}

void UserCacheManager::UpdateCacheNode(UserCacheNode &node)
{
	long long uuid = node.uuid;
	m_user_node_map[uuid] = node;
}

void UserCacheManager::GetUserName(const UserID &user_id, GameName user_name)
{
	UserCacheNode *uesr_node = this->GetUserNode(user_id);
	if (NULL != uesr_node) uesr_node->GetName(user_name);
}

void UserCacheManager::GetUserName(int uid, GameName user_name)
{
	UserCacheNode *uesr_node = this->GetUserNode(uid);
	if (NULL != uesr_node) uesr_node->GetName(user_name);
}

void UserCacheManager::UpdateUserNameCache(std::string user_name, long long uuid, bool is_online)
{
	UserStatusNode node;
	node.uuid = uuid;
	node.is_online = is_online;

	m_name_uid_map[user_name] = node;
	m_uid_status_map[uuid] = node;

	if (!is_online)
	{
		UserCacheNode *user_node = this->GetUserNodeByUUID(uuid);
		if (NULL != user_node)
		{
			user_node->last_logout_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		}
	}
}

void UserCacheManager::UpdateAvatarType(long long uuid, short avatar_type)
{
	UserCacheNode *user_node = this->GetUserNodeByUUID(uuid);
	if (NULL != user_node)
	{
		user_node->cur_use_avatar_type = avatar_type;
	}
}

void UserCacheManager::UpdateUserNameCache(Role *role, bool is_online)
{
	if (NULL == role)
	{
		return;
	}

	std::string user_name = role->GetName();
	long long uuid = UniqueUserIDToLongLong(role->GetUniqueUserID());

	this->UpdateUserNameCache(user_name, uuid, is_online);

	const static int NET_ID_MAX_COUNT = 512;

	int netid_count = 0;
	static GSNetID netid_list[NET_ID_MAX_COUNT];

	{
		std::set<UserID> related_userid_list;

		{
			// 队友
			if (role->GetTeamInfo()->InTeam())
			{
				Team *team = role->GetTeamInfo()->GetMyTeam();
				if (NULL != team)
				{
					int member_uid_list[MAX_TEAM_MEMBER_NUM] = {0};
					int member_count = team->GetMemberUidList(member_uid_list, MAX_TEAM_MEMBER_NUM);

					for (int i = 0; i < member_count; ++ i)
					{
						if (member_uid_list[i] != role->GetUID())
						{
							related_userid_list.insert(IntToUid(member_uid_list[i]));
						}
					}
				}
			}
		}
		
		{
			// 好友和仇人
			static FriendListParam friend_p;
			role->GetFriendManager()->GetFriendList(&friend_p);

			for (int i = 0; i < friend_p.count; ++ i)
			{
				related_userid_list.insert(IntToUid(friend_p.friend_list[i].friend_uid));
			}

			static EnemyListParam enemy_p;
			role->GetFriendManager()->GetEnemyList(&enemy_p);
			
			for (int i = 0; i < enemy_p.count; ++ i)
			{
				related_userid_list.insert(IntToUid(enemy_p.enemy_list[i].enemy_uid));
			}
		}

		for (std::set<UserID>::iterator it = related_userid_list.begin(); it != related_userid_list.end() && netid_count < NET_ID_MAX_COUNT; ++ it)
		{
			Role *role = World::GetInstWorld()->GetSceneManager()->GetRole(*it);
			if (NULL != role)
			{
				netid_list[netid_count] = role->GetNetId();
				++ netid_count;
			}
		}
	}

	if (netid_count > 0)
	{
		Protocol::SCOtherUserOnlineStatus ouos;
		UniqueUserID unique_user_id = LongLongToUniqueUserID(uuid);
		ouos.user_id = UidToInt(unique_user_id.user_id);
		ouos.is_online = (is_online ? 1 : 0);
		ouos.reserve_ch = 0;
		ouos.reserve_sh = 0;

		UserCacheNode *user_node = this->GetUserNodeByUUID(uuid);
		if (NULL != user_node)
		{
			ouos.last_logout_timestamp = user_node->last_logout_timestamp;
		}

		EngineAdapter::Instance().NetMulSend(netid_list, netid_count, (const char*)&ouos, sizeof(ouos));
	}
}

bool UserCacheManager::IsUserOnline(int uid)
{
	return this->IsUserOnline(IntToUid(uid));
}

bool UserCacheManager::IsUserOnline(UserID user_id)
{
	if (CrossConfig::Instance().IsHiddenServer())
	{
		return false;
	}

	int plat_type = LocalConfig::Instance().GetPlatType();
	long long unique_uid = UniqueUserIDToLongLong(UniqueUserID(plat_type, user_id));

	std::map<long long, UserStatusNode>::iterator uid_status_it = m_uid_status_map.find(unique_uid);
	if (uid_status_it != m_uid_status_map.end())
	{
		return uid_status_it->second.is_online;
	}

	return false;
}

bool UserCacheManager::IsUserOnlineByUUID(long long uuid)
{
	std::map<long long, UserStatusNode>::iterator uid_status_it = m_uid_status_map.find(uuid);
	if (uid_status_it != m_uid_status_map.end())
	{
		return uid_status_it->second.is_online;
	}

	return false;
}

int UserCacheManager::CountOfUser()
{
	int count = (int)m_user_node_map.size();
	return count;
}

void UserCacheManager::OnResetName(Role *role, GameName old_name)
{
	if (NULL == role)
	{
		return;
	}

	m_name_uid_map.erase(old_name);
	this->UpdateUserNameCache(role, true);

	std::map<long long, UserCacheNode>::iterator it = m_user_node_map.find(UniqueUserIDToLongLong(role->GetUniqueUserID()));
	if (m_user_node_map.end() != it)
	{
		role->GetName(it->second.user_name);
	}
}

int UserCacheManager::GetUserIDList(int &from, int user_count, UserID *user_list, UserCacheFilterFunc filter_func, void **func_param)
{
	if (from < 0 || user_count <= 0 || NULL == user_list || m_uid_status_map.empty() || from >= (int)m_uid_status_map.size())
	{
		return 0;
	}

	int get_count = 0;

	std::map<long long, UserCacheNode>::iterator it = m_user_node_map.begin();
	advance(it, from);

	for (; it != m_user_node_map.end() && get_count < user_count; ++ it)
	{
		++ from;

		if (NULL != filter_func && !filter_func(it->second, func_param))
		{
			continue;
		}

		UniqueUserID unique_user_id = LongLongToUniqueUserID(it->first);

		user_list[get_count] = unique_user_id.user_id;
		++ get_count;
	}

	return get_count;
}


