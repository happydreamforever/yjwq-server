#include "rmisystem.h"
#include "servercommon/darmi/dasystem.h"

#include "databaselayer.h"
#include "engineadapter.h"

#include "servercommon/struct/system/publicnoticelist.h"
#include "servercommon/struct/system/cmdlist.h"

#include "servercommon/servercommon.h"

USE_DATAACCESS_VAR();
OLD_USE_INTERNAL_NETWORK();

RMISystemObject::RMISystemObject()
{
	m_method_list[dataaccessrmi::system::GET_PUBLIC_NOTICE] = __GetPublicNotice;
	m_method_list[dataaccessrmi::system::GET_CMD] = __GetCmd;
}

RMISystemObject::~RMISystemObject()
{
}

void RMISystemObject::__free()
{
	delete this;
}

const char * RMISystemObject::__get_obj_id()
{
	return dataaccessrmi::SYSTEM;
}

int RMISystemObject::__GetPublicNotice(TLVUnserializer &in_param, TLVSerializer *out_param)
{
	if (out_param->MaxSize() - out_param->Size() < 8192)
	{
		return rmi::DispatchOutParamBuffTooShort;
	}

	PublicNoticeList param;
	param.count = 0;

	int result = GetPublicNotice(&param);
	out_param->Push(result);
	if (result == 0)
	{
		param.Serialize(*out_param);
	}

	return rmi::DispatchOK;
}

int RMISystemObject::GetPublicNotice(PublicNoticeList *notice_list)
{
	INIT_STMT(conn, stmt, -1)

	conn->begin(false);

	DBCommand *publicnoticecommand = DataBaseLayer::Instance().GetCommand(tabledef::TABLE_PUBLICNOTICE);

	long long now = (long long)EngineAdapter::Instance().Time();

	QueryCondition notice_condition;
	notice_condition.query_num = PublicNoticeList::MAX_PUBLICNOTICE_NUM;

	CmpNode notice_node1(tabledef::PUBLICNOTICE_IS_FORBID);
	notice_node1.SetInt32(0);
	notice_node1.SetEqualType(EQUAL_TYPE_EQUAL);
	notice_condition.cmp_list.push_back(notice_node1);

	CmpNode notice_node2(tabledef::PUBLICNOTICE_END_SEND_TIME);
	notice_node2.SetLong64(now);
	notice_node2.SetEqualType(EQUAL_TYPE_GRANTER);
	notice_condition.cmp_list.push_back(notice_node2);

	DataAdapterList publicnotice_list;
	int ret = publicnoticecommand->Find(stmt, notice_condition, &publicnotice_list, true, false);
	if (ret < 0)
	{
		conn->rollback();
		return ret;
	}

	int count = 0;
	DataAdapterList::iterator i = publicnotice_list.begin(); 

	for (; i != publicnotice_list.end() && count < PublicNoticeList::MAX_PUBLICNOTICE_NUM; ++i)
	{
		notice_list->notice_list[count].notice_id = i->m_data_area[tabledef::PUBLICNOTICE_IDPUBLICNOTICE].vint;
		notice_list->notice_list[count].creator = i->m_data_area[tabledef::PUBLICNOTICE_CREATOR].vcharp;
		notice_list->notice_list[count].notice = i->m_data_area[tabledef::PUBLICNOTICE_CONTENT].vcharp;
		notice_list->notice_list[count].type = i->m_data_area[tabledef::PUBLICNOTICE_TYPE].vint;
		notice_list->notice_list[count].color = i->m_data_area[tabledef::PUBLICNOTICE_COLOR].vint;
		notice_list->notice_list[count].urgent = i->m_data_area[tabledef::PUBLICNOTICE_IS_URGENT].vint;
		notice_list->notice_list[count].begin_time = i->m_data_area[tabledef::PUBLICNOTICE_BEGIN_SEND_TIME].vint64;
		notice_list->notice_list[count].end_time = i->m_data_area[tabledef::PUBLICNOTICE_END_SEND_TIME].vint64;
		notice_list->notice_list[count].send_interval = i->m_data_area[tabledef::PUBLICNOTICE_SEND_INTERVAL].vint64;

		if (notice_list->notice_list[count].urgent)
		{
			if (now > i->m_data_area[tabledef::PUBLICNOTICE_NEXT_SEND_TIME].vint64)
			{
				++ count;
				
				i->m_data_area[tabledef::PUBLICNOTICE_NEXT_SEND_TIME].vint64 = now + i->m_data_area[tabledef::PUBLICNOTICE_SEND_INTERVAL].vint64;
				publicnoticecommand->Update(stmt, *i, false);
			}
		}
		else 
		{
			++ count;
		}
		
		i->Free();
	}

	for (; i != publicnotice_list.end(); ++i)
	{
		i->Free();
	}

	notice_list->count = count;

	conn->commit();

	return 0;
}

int RMISystemObject::__GetCmd(TLVUnserializer &in_param, TLVSerializer *out_param)
{
	if (out_param->MaxSize() - out_param->Size() < 8192)
	{
		return rmi::DispatchOutParamBuffTooShort;
	}

	char type = 0;
	bool ret = in_param.Pop(&type);
	if (!ret) return rmi::DispatchParamError;

	CmdList param;
	param.count = 0;

	int result = GetCmd(type, &param);
	out_param->Push(result);
	if (result == 0)
	{
		param.Serialize(*out_param);
	}

	return rmi::DispatchOK;
}
int RMISystemObject::GetCmd(char type, CmdList *cmd_list)
{
	INIT_STMT(conn, stmt, -1)

	conn->begin(false);

	DBCommand *cmdcommand = DataBaseLayer::Instance().GetCommand(tabledef::TABLE_COMMAND);

	QueryCondition cmd_condition;
	cmd_condition.query_num = CmdList::MAX_CMD_NUM;

	CmpNode cmd_node1(tabledef::COMMAND_CONFIRMTIME);
	cmd_node1.SetInt32(0);
	cmd_condition.cmp_list.push_back(cmd_node1);

	CmpNode cmd_node2(tabledef::COMMAND_TYPE);
	cmd_node2.SetByte(type);
	cmd_condition.cmp_list.push_back(cmd_node2);

	DataAdapterList command_list;
	int ret = cmdcommand->Find(stmt, cmd_condition, &command_list, true, false);
	if (ret < 0)
	{
		conn->rollback();
		return ret;
	}

	long long now = (long long)EngineAdapter::Instance().Time();

	int count = 0;
	DataAdapterList::iterator i = command_list.begin(); 

	for (; i != command_list.end() && count < CmdList::MAX_CMD_NUM; ++i)
	{
		cmd_list->cmd_list[count].cmd_id = i->m_data_area[tabledef::COMMAND_IDCOMMAND].vint;
		cmd_list->cmd_list[count].creator = i->m_data_area[tabledef::COMMAND_CREATOR].vcharp;
		cmd_list->cmd_list[count].cmd = i->m_data_area[tabledef::COMMAND_CMD].vcharp;
		++count;

		i->m_data_area[tabledef::COMMAND_CONFIRMTIME].vint64 = now;
		cmdcommand->Update(stmt, *i, false);

		i->Free();
	}

	for (; i != command_list.end(); ++i)
	{
		i->Free();
	}

	cmd_list->count = count;

	conn->commit();

	return 0;
}


