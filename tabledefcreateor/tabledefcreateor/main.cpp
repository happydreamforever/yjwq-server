
#include "my_global.h"
#include "mysql.h"

#include "operator.h"
#include "argloader.h"

//#include <stdio.h>
//#include <sstream>
//#include <fstream>
//
#include <string>
#include <vector>


void handleHead(std::string& path)
{
	setPath(path);
	writeRegistertables_H_Head();
	writeRegistertables_CPP_Head();
	writeTabledef_H_Head();
	writeTabledef_CPP_Head();
	writeTableID_H_Head();
	writeTableFactroy_CPP_Head();
	writeTableFieldID_H_Head();
}
void handleMidd(std::string tablename, MYSQL_RES* m_res)
{
	writeRegistertables_H_Class(tablename, m_res);
	writeRegistertables_CPP_Class(tablename, m_res);
	writeTabledef_H_InitArg(tablename);
	writeTabledef_CPP_InitArg(tablename, m_res);
	writeTableID_H_Enum(tablename);
	writeTableFactroy_CPP_OPER(tablename);
	writeTableFieldID_H_Enum(tablename, m_res);
}
void handleTail()
{
	writeRegistertables_H_Tail();
	writeRegistertables_CPP_Tail();
	writeTabledef_H_Tail();
	writeTabledef_CPP_Tail();
	writeTableID_H_Tail();
	writeTableFactroy_CPP_Tail();
	writeTableFieldID_H_Tail();
}
void dothearg(int argc, char* argv[], std::string& ip_str, unsigned int& port, std::string& user, std::string& pw, std::string& db, std::string& path);

int main(int argc, char* argv[])
{
	std::string ip_str = "127.0.0.1";
	unsigned int port = 3306;
	std::string user = "root";
	std::string pw = "root";
	std::string db = "mmoarpg";
	std::string path = "F:\\work\\server\\server\\tabledefcreateor\\debug";

	dothearg(argc, argv, ip_str, port, user, pw, db, path);

	MYSQL m_mysql;
	MYSQL_RES *m_res;
	MYSQL_ROW row;
	int ret = 0;
	std::vector<std::string> tables;

	//连接数据库
	mysql_init(&m_mysql);
	if (!mysql_real_connect(&m_mysql,ip_str.c_str(), user.c_str(), pw.c_str(), db.c_str(), port, NULL, 0))
	{
		printf("connect:\t%d,%s\n",mysql_errno(&m_mysql),mysql_error(&m_mysql));
		system("pause");
		return 0;
	}

	//获取表名
	ret = mysql_query(&m_mysql, "show tables ");
	if (0 != ret)
	{
		printf("query err %d %s\n", mysql_errno(&m_mysql), mysql_error(&m_mysql));
		system("pause");
		return 0;
	}
	m_res = mysql_store_result(&m_mysql);
	while((row = mysql_fetch_row(m_res)))
	{
		tables.push_back(row[0]);
	}
	mysql_free_result(m_res);

	handleHead(path);

	//获取各表字段信息
	std::vector<std::string>::iterator iter;
	for (iter=tables.begin(); iter!=tables.end(); ++iter)
	{
		std::string tablename = (*iter).c_str();
		printf("table name: %s is beginning!\n", tablename.c_str());
		
		std::string sqlstr = "select * from ";
		sqlstr += tablename;

		ret = mysql_query(&m_mysql, sqlstr.c_str());
		if (0 != ret)
		{
			printf("query err %d %s\n", mysql_errno(&m_mysql), mysql_error(&m_mysql));
			system("pause");
			return 0;
		}
		m_res = mysql_store_result(&m_mysql);

		handleMidd(tablename, m_res);

		printf("table name: %s is finish!\n", tablename.c_str());
	}

	handleTail();

	mysql_close(&m_mysql);
	system("pause");
	return 0;
}


void dothearg(int argc, char* argv[], std::string& ip_str, unsigned int& port, std::string& user, std::string& pw, std::string& db, std::string& path)
{

	std::vector<std::string> strvalues;
	std::vector<unsigned int> intvalues;

	ArgLoader arg_loader;
	arg_loader.Parse(argc, argv);

	if (arg_loader.IsExist("h") || arg_loader.IsExist("help"))
	{
		printf("数据层文件自动生成工具\n"\
			"用法：%s -选项 [参数]\n"\
			"例如：%s -ip 127.0.0.1\n"\
			"-ip 参数\t\t数据库ip(默认127.0.0.1)\n"\
			"-port 参数\t\t数据库端口(默认3306)\n"\
			"-user 参数\t\t数据库用户名(默认root)\n"\
			"-pw 参数\t\t数据库密码(默认123456)\n"\
			"-db 参数\t\t数据库名称(默认mmoarpg)\n"\
			"-path 参数\t\t导出文件目录(默认当前目录)\n"
			, argv[0], argv[0]);
		system("pause");
		exit(0);
	}

	if (arg_loader.GetVal("ip", strvalues))
	{
		ip_str = strvalues[0];
	}
	if (arg_loader.GetVal("port", intvalues))
	{
		port = intvalues[0];
	}
	if (arg_loader.GetVal("user", strvalues))
	{
		user = strvalues[0];
	}
	if (arg_loader.GetVal("pw", strvalues))
	{
		pw = strvalues[0];
	}
	if (arg_loader.GetVal("db", strvalues))
	{
		db = strvalues[0];
	}
	if (arg_loader.GetVal("path", strvalues))
	{
		path = strvalues[0];
	}
}