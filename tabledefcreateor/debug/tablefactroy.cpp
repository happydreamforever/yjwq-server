

#include "tablefactroy.h"

#include "dbopera/dataadapter.h"
#include "dbopera/dbcommand.h"
#include "cache/cachecommand.h"

#include "tabledef/tabledef.h"
#include "tabledef/registertables.h"
#include "tabledef/tableid.h"

namespace tabledef
{

CommandManager::OperatorList GetTableFactroy()
{
	CommandManager::OperatorList operalist;
	CommandManager::TableOperator oper;
	TableInitArg arg;


	arg = GetaccountgoldTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<accountgold>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_ACCOUNTGOLD;
	operalist.push_back(oper);

	arg = GetaccountidentityTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<accountidentity>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_ACCOUNTIDENTITY;
	operalist.push_back(oper);

	arg = GetachieveTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<achieve>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_ACHIEVE;
	operalist.push_back(oper);

	arg = GetblacklistsTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<blacklists>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_BLACKLISTS;
	operalist.push_back(oper);

	arg = GetcampTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<camp>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_CAMP;
	operalist.push_back(oper);

	arg = GetcommandTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<command>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_COMMAND;
	operalist.push_back(oper);

	arg = GetcrossrecordTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<crossrecord>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_CROSSRECORD;
	operalist.push_back(oper);

	arg = GetcrossstatusTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<crossstatus>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_CROSSSTATUS;
	operalist.push_back(oper);

	arg = GetdailyfindTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<dailyfind>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_DAILYFIND;
	operalist.push_back(oper);

	arg = GetenemyTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<enemy>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_ENEMY;
	operalist.push_back(oper);

	arg = GetfriendsTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<friends>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_FRIENDS;
	operalist.push_back(oper);

	arg = GetguildTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<guild>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_GUILD;
	operalist.push_back(oper);

	arg = GetguildachieveTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<guildachieve>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_GUILDACHIEVE;
	operalist.push_back(oper);

	arg = GetguildapplyforTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<guildapplyfor>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_GUILDAPPLYFOR;
	operalist.push_back(oper);

	arg = GetguildeventTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<guildevent>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_GUILDEVENT;
	operalist.push_back(oper);

	arg = GetguildmemberTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<guildmember>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_GUILDMEMBER;
	operalist.push_back(oper);

	arg = GetguildstorageTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<guildstorage>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_GUILDSTORAGE;
	operalist.push_back(oper);

	arg = GetguildunionTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<guildunion>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_GUILDUNION;
	operalist.push_back(oper);

	arg = Getguildunion_applyforTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<guildunion_applyfor>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_GUILDUNION_APPLYFOR;
	operalist.push_back(oper);

	arg = GethotkeyTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<hotkey>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_HOTKEY;
	operalist.push_back(oper);

	arg = GetitemlistTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<itemlist>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_ITEMLIST;
	operalist.push_back(oper);

	arg = GetlingmaiTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<lingmai>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_LINGMAI;
	operalist.push_back(oper);

	arg = GetloginTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<login>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_LOGIN;
	operalist.push_back(oper);

	arg = GetmailTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<mail>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_MAIL;
	operalist.push_back(oper);

	arg = GetmountTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<mount>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_MOUNT;
	operalist.push_back(oper);

	arg = GetofflineregisterTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<offlineregister>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_OFFLINEREGISTER;
	operalist.push_back(oper);

	arg = GetpersonrankTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<personrank>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_PERSONRANK;
	operalist.push_back(oper);

	arg = GetpetTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<pet>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_PET;
	operalist.push_back(oper);

	arg = GetpublicnoticeTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<publicnotice>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_PUBLICNOTICE;
	operalist.push_back(oper);

	arg = GetpublicsaleTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<publicsale>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_PUBLICSALE;
	operalist.push_back(oper);

	arg = GetroleTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<role>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_ROLE;
	operalist.push_back(oper);

	arg = Getrole_attr_detailTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<role_attr_detail>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_ROLE_ATTR_DETAIL;
	operalist.push_back(oper);

	arg = Getrole_attr_detail2TableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<role_attr_detail2>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_ROLE_ATTR_DETAIL2;
	operalist.push_back(oper);

	arg = Getrole_id_mapTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<role_id_map>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_ROLE_ID_MAP;
	operalist.push_back(oper);

	arg = Getrole_name_mapTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<role_name_map>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_ROLE_NAME_MAP;
	operalist.push_back(oper);

	arg = GetroleskillTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<roleskill>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_ROLESKILL;
	operalist.push_back(oper);

	arg = GetshizhuangTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<shizhuang>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_SHIZHUANG;
	operalist.push_back(oper);

	arg = GetsystemmailTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<systemmail>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_SYSTEMMAIL;
	operalist.push_back(oper);

	arg = Getsystemmail_eventTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<systemmail_event>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_SYSTEMMAIL_EVENT;
	operalist.push_back(oper);

	arg = GettaskphaseTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<taskphase>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_TASKPHASE;
	operalist.push_back(oper);

	arg = GettaskrecorderTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<taskrecorder>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_TASKRECORDER;
	operalist.push_back(oper);

	arg = GetteamrankTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<teamrank>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_TEAMRANK;
	operalist.push_back(oper);

	arg = GetworldstatusTableDef();
	oper.table = new MataTableDef();
	oper.command = new DBCommand();
	oper.cache = new CacheCommand<worldstatus>();
	oper.table->Init(arg);
	oper.table->m_table_id = TABLE_WORLDSTATUS;
	operalist.push_back(oper);

	return operalist;
}
}

