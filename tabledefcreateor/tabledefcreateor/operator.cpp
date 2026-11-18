
#include "my_global.h"
#include "mysql.h"


#include "defTemplate.h"
#include "operator.h"
#include <sstream>

#define MAX_MEM_LEN 1024 * 4 * 2

std::string PATH;


void toupper(const char *str, char *upcase_str)
{
	static int interval = 'a' - 'A';

	const char *p = str;
	char *q = upcase_str;
	while(*q = *p++)
	{
		if (*q >= 'a' && *q <= 'z')
		{
			*q -= interval;
		}
		++q;
	}
}

std::string getTypeStr(int mysqltype)
{
	switch(mysqltype)
	{
	case MYSQL_TYPE_TINY:
		return "vchar";
	case MYSQL_TYPE_LONG:
		return "vint";
	case MYSQL_TYPE_LONGLONG:
		return "vint64";
	case MYSQL_TYPE_DOUBLE:
	case MYSQL_TYPE_FLOAT:
		return "vdouble";
	case MYSQL_TYPE_VAR_STRING:
	case MYSQL_TYPE_STRING:
		return "vcharp";
	default:
		//assert(false);
		return "ERR";//"特殊信息：数据库字段信息配置出错！";
	}
}
std::string getAdapterType(int mysqltype, int* len)
{
	switch(mysqltype)
	{
	case MYSQL_TYPE_TINY:
		*len = 1;
		return "DATYPE_CHAR";
	case MYSQL_TYPE_LONG:
		*len = 4;
		return "DATYPE_INT";
	case MYSQL_TYPE_LONGLONG:
		*len = 8;
		return "DATYPE_LONG64";
	case MYSQL_TYPE_DOUBLE:
	case MYSQL_TYPE_FLOAT:
		*len = 8;
		return "DATYPE_DOUBLE";
	case MYSQL_TYPE_VAR_STRING:
	case MYSQL_TYPE_STRING:
		return "DATYPE_STRING";
	default:
		//assert(false);
		return "ERR";//"特殊信息：数据库字段信息配置出错！";
	}
}
std::string getFastDBTypeStr(int mysqltype)
{
	switch(mysqltype)
	{
	case MYSQL_TYPE_TINY:
		return "int1";
	case MYSQL_TYPE_LONG:
		return "int4";
	case MYSQL_TYPE_LONGLONG:
		return "int8";
	case MYSQL_TYPE_FLOAT:
	case MYSQL_TYPE_DOUBLE:
		return "real8";
	case MYSQL_TYPE_VAR_STRING:
	case MYSQL_TYPE_STRING:
		return "const char*";
	default:
		//assert(false);
		return "特殊信息：数据库字段信息配置出错！";
	}
}

void setPath(std::string path)
{
	PATH=path;
	if (PATH[PATH.length()-1]!='/')
	{
		PATH+='/';
	}
	int ret = _access( PATH.c_str(), 0 );
	if (-1 == ret)
	{
		printf("路径出错了！\n");
		system("pause");
		exit(0);
	}
}

std::ofstream registertablesH;
void writeRegistertables_H_Head( )
{
	std::string tmp = (PATH + "registertables.h");
	registertablesH.open(tmp.c_str());
	registertablesH<<REGISTER_H_HEAD;
}
void writeRegistertables_H_Tail()
{
	registertablesH<<REGISTER_H_TAIL;
	registertablesH.close();
}
void writeRegistertables_H_Class(std::string tablename, MYSQL_RES* m_res)
{
	MYSQL_FIELD *field;
	int fieldlen = m_res->field_count;
	int i = 0;
	std::string idName;

	char* classfield = new char[MAX_MEM_LEN];
	char* classfundefine = new char[MAX_MEM_LEN];
	char* classdesc = new char[MAX_MEM_LEN];
	memset(classfield,0,MAX_MEM_LEN);
	memset(classfundefine,0,MAX_MEM_LEN);
	memset(classdesc,0,MAX_MEM_LEN);

	std::ostringstream _classfield;
	std::ostringstream _classdesc;


	mysql_field_seek(m_res,0);
	while((field = mysql_fetch_field(m_res)))
	{
		char* fielddesc = new char[MAX_MEM_LEN];
		char* typedesc = new char[MAX_MEM_LEN];
		memset(fielddesc,0,MAX_MEM_LEN);
		memset(typedesc,0,MAX_MEM_LEN);

		++i;
		std::string fieldtype = getFastDBTypeStr(field->type);

		sprintf(fielddesc,REGISTER_H_CLASS_FIELD(fieldtype.c_str(),field->name) );

		if (field->flags & PART_KEY_FLAG)
		{
			if (field->flags & PRI_KEY_FLAG)
			{
				idName = field->name;
			}
			sprintf(typedesc,REGISTER_H_CLASS_KEY_DES);
		}
		else
		{
			sprintf(typedesc,REGISTER_H_CLASS_FIELD_DES);
		}
		if (i<fieldlen)
		{
			typedesc[strlen(typedesc)]=',';
		}
		typedesc[strlen(typedesc)]='\n';

		_classfield<<fielddesc;
		_classdesc<<typedesc;
	}

	if (""==idName)
	{
		printf("表%s 没有主键！中断",tablename.c_str());
		system("pause");
		return;
	}

	sprintf(classfield,REGISTER_H_CLASS_FIELDS, _classfield.str().c_str());
	sprintf(classfundefine,REGISTER_H_CLASS_FUN_DEFINE,idName.c_str());
	sprintf(classdesc,REGISTER_H_CLASS_TYPE_DESCRIPTORS, _classdesc.str().c_str());


	//拼凑整个类信息
	char clasInfo[MAX_MEM_LEN]={0};
	sprintf(clasInfo,REGISTER_H_CLASS(tablename.c_str(),classfield,classfundefine,classdesc));
	registertablesH<<clasInfo;
}

std::ofstream registertablesCPP;
void writeRegistertables_CPP_Head()
{
	registertablesCPP.open( (PATH + "registertables.cpp").c_str() );
	registertablesCPP<<REGISTER_CPP_HEAD;
}
void writeRegistertables_CPP_Tail()
{
	registertablesCPP<<REGISTER_CPP_TAIL;
	registertablesCPP.close();
}

void writeRegistertables_CPP_Class(std::string tablename, MYSQL_RES* m_res)
{
	MYSQL_FIELD *field;
	int fieldlen = m_res->field_count;
	int i = 0;

	std::ostringstream classUpdate;
	std::ostringstream classSave;

	mysql_field_seek(m_res,0);
	while((field = mysql_fetch_field(m_res)))
	{
		char* updateStmt = new char[MAX_MEM_LEN];
		memset(updateStmt, 0, MAX_MEM_LEN);
		char* saveStmt = new char[MAX_MEM_LEN];
		memset(saveStmt, 0, MAX_MEM_LEN);

		std::string fieldtype = getFastDBTypeStr(field->type);
		sprintf(updateStmt, REGISTER_CPP_UPDATE(field->name, i, getTypeStr(field->type).c_str()));

		if (getTypeStr(field->type)=="vcharp")
		{
			sprintf(saveStmt, REGISTER_CPP_SAVE_CHARS(getTypeStr(field->type).c_str(), i,field->name));
		}
		else
		{
			sprintf(saveStmt, REGISTER_CPP_SAVE_NOCHARS(getTypeStr(field->type).c_str(), i,field->name));
		}
		++i;
		classUpdate<<updateStmt;
		classSave<<saveStmt;
	}

	//printf("%s\n%s",classUpdate.str().c_str(),classSave.str().c_str());

	//拼凑整个类信息
	char* classInfo = new char[MAX_MEM_LEN*3];
	memset(classInfo, 0, MAX_MEM_LEN*3);
	sprintf(classInfo,REGISTER_CPP_CLASS(tablename.c_str(), classUpdate.str().c_str(), classSave.str().c_str()));
	//printf("%s",classInfo);
	//system("pause");
	registertablesCPP<<classInfo;
}


std::ofstream tabledefH;
void writeTabledef_H_Head()
{
	tabledefH.open( (PATH + "tabledef.h").c_str() );
	tabledefH<<TABLEDEF_H_HEAD;
}
void writeTabledef_H_InitArg(std::string tablename)
{
	char* funDef = new char[MAX_MEM_LEN];
	memset(funDef, 0, MAX_MEM_LEN);
	sprintf(funDef,TABLEDEF_H_TABLEINITARG, tablename.c_str());
	tabledefH<<funDef;
}
void writeTabledef_H_Tail()
{
	tabledefH<<TABLEDEF_H_TAIL;
	tabledefH.close();
}


std::ofstream tabledefCPP;
void writeTabledef_CPP_Head()
{
	tabledefCPP.open((PATH + "tabledef.cpp").c_str());
	tabledefCPP<<TABLEDEF_CPP_HEAD;
}
void writeTabledef_CPP_Tail()
{
	tabledefCPP<<TABLEDEF_CPP_TAIL;
	tabledefCPP.close();
}
void writeTabledef_CPP_InitArg(std::string tablename, MYSQL_RES* m_res)
{
	MYSQL_FIELD *field;
	int fieldlen = m_res->field_count;
	int i = 0;
	int idindex=-1;

	std::ostringstream allfunfield;


	mysql_field_seek(m_res,0);
	while((field = mysql_fetch_field(m_res)))
	{
		char* funfield = new char[MAX_MEM_LEN];
		memset(funfield, 0, MAX_MEM_LEN);

		int len=-1;
		std::string fieldtype = getAdapterType(field->type, &len);
		if (fieldtype == "DATYPE_STRING")
		{
			len = field->length;
		}
		sprintf(funfield,TABLEDEF_CPP_FIELD(i,fieldtype.c_str(),field->name,len));
		if (field->flags & PRI_KEY_FLAG)
		{
			idindex = i;
		}

		//printf("%s",funfield);
		allfunfield<<funfield;	
		++i;
	}
	if (idindex == -1)
	{
		printf("%s没有主键，生成错误\n",tablename.c_str());
		assert(false);
	}

	char* funHead = new char[MAX_MEM_LEN];
	memset(funHead, 0, MAX_MEM_LEN);

	sprintf(funHead, TABLEDEF_CPP_FUN_HEAD(tablename.c_str(),idindex,i));
	//printf("%s",funHead);
	//char classFun[1024*4]={0};
	//sprintf(classFun,"%s%s%s",funHead,allfunfield.str().c_str(),TABLEDEF_CPP_FUN_TAIL);
	//printf("%s",classFun);
	//system("pause");

	tabledefCPP<<funHead<<allfunfield.str().c_str()<<TABLEDEF_CPP_FUN_TAIL;
}


std::ofstream tablefactroyCPP;
void writeTableFactroy_CPP_Head()
{
	tablefactroyCPP.open( (PATH + "tablefactroy.cpp").c_str() );
	tablefactroyCPP<<TABLEFACTROY_CPP_HEAD;
}
void writeTableFactroy_CPP_Tail()
{
	tablefactroyCPP<<TABLEFACTROY_CPP_TAIL;
	tablefactroyCPP.close();
}


void writeTableFactroy_CPP_OPER(std::string tablename)
{
	char* tmp = new char[MAX_MEM_LEN];
	memset(tmp, 0, MAX_MEM_LEN);

	char table_name_upcase[MAX_MEM_LEN] = {0};
	toupper(tablename.c_str(),table_name_upcase);

	sprintf(tmp,TABLEFACTROY_CPP_OPER(tablename.c_str(), table_name_upcase));
	tablefactroyCPP<<tmp;
}


std::ofstream tableidH;
void writeTableID_H_Head()
{
	tableidH.open( (PATH + "tableid.h").c_str() );
	tableidH<<TABLE_ID_HEAD;
}
void writeTableID_H_Tail()
{
	tableidH<<TABLE_ID_TAIL;
	tableidH.close();
}
void writeTableID_H_Enum(std::string tablename)
{
	char* tmp = new char[MAX_MEM_LEN];
	memset(tmp, 0, MAX_MEM_LEN);

	char table_name_upcase[MAX_MEM_LEN] = {0};
	toupper(tablename.c_str(),table_name_upcase);

	sprintf(tmp,TABLE_ID_TABLES(table_name_upcase));

	tableidH<<tmp;
}


std::ofstream tablefieldidH;
void writeTableFieldID_H_Head()
{
	tablefieldidH.open( (PATH + "tablefieldid.h").c_str() );
	tablefieldidH<<TABLE_FIELD_ID_HEAD;
}
void writeTableFieldID_H_Tail()
{
	tablefieldidH<<TABLE_FIELD_ID_TAIL;
	tablefieldidH.close();
}
void writeTableFieldID_H_Enum(std::string tablename, MYSQL_RES* m_res)
{
	MYSQL_FIELD *field;
	int fieldlen = m_res->field_count;
	int i = 0;

	std::ostringstream enumBody;


	char* enumHead = new char[MAX_MEM_LEN];
	memset(enumHead, 0, MAX_MEM_LEN);

	char* tablenameup = new char[MAX_MEM_LEN];
	memset(tablenameup, 0, MAX_MEM_LEN);
	toupper(tablename.c_str(),tablenameup);

	sprintf(enumHead,TABLE_FIELD_ID_TABLEFIELDS_HEAD(tablenameup));
	enumBody<<enumHead;

	mysql_field_seek(m_res,0);
	while((field = mysql_fetch_field(m_res)))
	{
		char* enumField = new char[MAX_MEM_LEN];
		memset(enumField, 0, MAX_MEM_LEN);

		char* temp = new char[MAX_MEM_LEN];
		memset(temp, 0, MAX_MEM_LEN);
		toupper(field->name, temp);

		sprintf( enumField,TABLE_FIELD_ID_FIELD(tablenameup,temp) );

		enumBody<<enumField;
	}
	char* enumTail = new char[MAX_MEM_LEN];
	memset(enumTail, 0, MAX_MEM_LEN);
	sprintf(enumTail,TABLE_FIELD_ID_TABLEFIELDS_TAIL(tablenameup));
	enumBody<<enumTail;

	tablefieldidH<<enumBody.str();
}

