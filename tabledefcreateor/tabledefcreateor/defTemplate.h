
#define REGISTER_H_CLASS_FIELD(type,name) "\t%s %s;\n",type,name
#define REGISTER_H_CLASS_FIELDS "%s"

#define REGISTER_H_CLASS_FUN_DEFINE "\n"\
	"\tvoid Update(const DataAdapter& v);\n"\
	"\tvoid Save(DataAdapter *v) const;\n"\
	"\tlong long GetId()const { return %s; }\n"

#define REGISTER_H_CLASS_KEY_DES "\t\tKEY(%s, INDEXED)",field->name
#define REGISTER_H_CLASS_FIELD_DES "\t\tFIELD(%s)",field->name
#define REGISTER_H_CLASS_TYPE_DESCRIPTORS "\n"\
	"\tTYPE_DESCRIPTOR((\n"\
	"%s"\
	"\t\t));\n"

#define REGISTER_H_CLASS(classname,fields,fundefine,typedesc) "\n\nclass %s\n{\npublic:\n%s\n%s\n%s\n};\n",classname,fields,fundefine,typedesc
#define REGISTER_H_HEAD "\n\n"\
	"#ifndef REGISTERTABLES_H\n"\
	"#define REGISTERTABLES_H\n\n"\
	"#include \"dbopera/dataadapter.h\"\n"\
	"#include \"fastdb.h\"\n"\
	"USE_FASTDB_NAMESPACE\n\n"\
	"namespace tabledef\n"\
	"{\n";
#define REGISTER_H_TAIL "\n"\
	"}\n"\
	"#endif\n\n"





#define REGISTER_CPP_UPDATE(_field, _i, _type) "\t%s = v.m_data_area[%d].%s;\n", _field, _i, _type
#define REGISTER_CPP_SAVE_NOCHARS(_type, _i, _field) "\tv->m_data_area[%d].%s = %s;\n", _i, _type, _field
#define REGISTER_CPP_SAVE_CHARS(_type, _i, _field) "\tv->m_data_area[%d].length = (unsigned int)strlen(%s); \n"\
	"\tmemcpy(v->m_data_area[%d].%s, %s, v->m_data_area[%d].length);\n", _i, _field, _i, _type, _field, _i
#define REGISTER_CPP_CLASS(_tablename,_update,_save) "\n"\
	"\nREGISTER(%s);\n"\
	"void %s::Update(const DataAdapter& v)\n"\
	"{\n"\
	"%s"\
	"}\n"\
	"void %s::Save(DataAdapter *v) const\n"\
	"{\n"\
	"%s"\
	"}", _tablename, _tablename, _update, _tablename, _save
#define REGISTER_CPP_HEAD "\n\n"\
	"#include \"registertables.h\"\n"\
	"#include <string.h>\n\n"\
	"namespace tabledef\n"\
	"{\n"
#define REGISTER_CPP_TAIL  "\n\n"\
	"}\n\n"





#define TABLEDEF_H_TABLEINITARG "\tTableInitArg Get%sTableDef();\n"
#define TABLEDEF_H_HEAD "\n\n"\
	"#ifndef TABLEDEF_H\n"\
	"#define TABLEDEF_H\n\n"\
	"#include \"dbopera/dataadapter.h\"\n\n"\
	"namespace tabledef\n"\
	"{\n"
#define TABLEDEF_H_TAIL	"}\n"\
	"\n"\
	"#endif\n"\
	"\n"\
	"\n"




#define TABLEDEF_CPP_FIELD(_i, _type, _name, _len) "\n"\
	"\targ.mata_data[%d].type = %s;\n"\
	"\targ.mata_data[%d].name = \"%s\";\n"\
	"\targ.mata_data[%d].length = %d;\n",_i, _type, _i, _name, _i, _len
#define TABLEDEF_CPP_FUN_HEAD(_tablename,_idindex,_fieldlen) "\n"\
	"TableInitArg Get%sTableDef()\n"\
	"{\n"\
	"\tTableInitArg arg;\n"\
	"\targ.table_id = 0;\n"\
	"\targ.key_id_index = %d;\n"\
	"\targ.table_name = \"%s\";\n"\
	"\targ.mata_data.resize(%d);\n", _tablename, _idindex, _tablename, _fieldlen
#define TABLEDEF_CPP_FUN_TAIL "\n"\
	"\treturn arg;\n"\
	"}\n"
#define TABLEDEF_CPP_HEAD "\n"\
	"#include \"tabledef.h\"\n"\
	"\n\n"\
	"namespace tabledef\n"\
	"{\n"
#define TABLEDEF_CPP_TAIL "\n\n"\
	"}\n\n"


#define TABLEFACTROY_CPP_OPER(_tablename,_tablenameid) "\n"\
	"\targ = Get%sTableDef();\n"\
	"\toper.table = new MataTableDef();\n"\
	"\toper.command = new DBCommand();\n"\
	"\toper.cache = new CacheCommand<%s>();\n"\
	"\toper.table->Init(arg);\n"\
	"\toper.table->m_table_id = TABLE_%s;\n"\
	"\toperalist.push_back(oper);\n",_tablename,_tablename,_tablenameid

#define TABLEFACTROY_CPP_HEAD "\n\n"\
	"#include \"tablefactroy.h\"\n\n"\
	"#include \"dbopera/dataadapter.h\"\n"\
	"#include \"dbopera/dbcommand.h\"\n"\
	"#include \"cache/cachecommand.h\"\n\n"\
	"#include \"tabledef/tabledef.h\"\n"\
	"#include \"tabledef/registertables.h\"\n"\
	"#include \"tabledef/tableid.h\"\n\n"\
	"namespace tabledef\n"\
	"{\n\n"\
	"CommandManager::OperatorList GetTableFactroy()\n"\
	"{\n"\
	"\tCommandManager::OperatorList operalist;\n"\
	"\tCommandManager::TableOperator oper;\n"\
	"\tTableInitArg arg;\n\n"
#define TABLEFACTROY_CPP_TAIL "\n"\
	"\treturn operalist;\n"\
	"}\n"\
	"}\n\n"


#define TABLE_ID_TABLES(_tablename) "\t\tTABLE_%s,\n",_tablename
#define TABLE_ID_HEAD "\n\n"\
	"#ifndef TABLEID_H\n"\
	"#define TABLEID_H\n\n"\
	"namespace tabledef\n"\
	"{\n"\
	"\tenum\n"\
	"\t{\n"
#define TABLE_ID_TAIL ""\
	"\t\tTABLE_COUNT,\n"\
	"\t};\n"\
	"}\n\n"\
	"#include \"tablefieldid.h\"\n\n"\
	"#endif\n\n"


#define TABLE_FIELD_ID_FIELD(tablename,field) "\t\t%s_%s,\n",tablename,field
#define TABLE_FIELD_ID_TABLEFIELDS_HEAD(tablename) \
	"\tenum TABLE_%s_FIELDS\n"\
	"\t{\n",tablename
#define TABLE_FIELD_ID_TABLEFIELDS_TAIL(tablename) \
	"\t\tTABLE_%s_MAXINDEX\n"\
	"\t};\n\n",tablename
#define TABLE_FIELD_ID_HEAD "\n\n"\
	"#ifndef TABLEFIELDID_H\n"\
	"#define TABLEFIELDID_H\n\n"\
	"namespace tabledef\n"\
	"{\n"
#define TABLE_FIELD_ID_TAIL ""\
	"}\n\n"\
	"#endif\n\n"


