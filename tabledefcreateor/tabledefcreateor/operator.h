
#ifndef OPERATOR_H
#define OPERATOR_H

#include <string>
#include <fstream>

struct st_mysql_res;
typedef st_mysql_res MYSQL_RES;

std::string getTypeStr(int mysqltype);
std::string getAdapterType(int mysqltype, int* len);
std::string getFastDBTypeStr(int mysqltype);

void setPath(std::string path);


void writeRegistertables_H_Head();
void writeRegistertables_H_Class(std::string tablename, MYSQL_RES* m_res);
void writeRegistertables_H_Tail();


void writeRegistertables_CPP_Head();
void writeRegistertables_CPP_Class(std::string tablename, MYSQL_RES* m_res);
void writeRegistertables_CPP_Tail();


void writeTabledef_H_Head();
void writeTabledef_H_InitArg(std::string tablename);
void writeTabledef_H_Tail();


void writeTabledef_CPP_Head();
void writeTabledef_CPP_InitArg(std::string tablename, MYSQL_RES* m_res);
void writeTabledef_CPP_Tail();


void writeTableFactroy_CPP_Head();
void writeTableFactroy_CPP_OPER(std::string tablename);
void writeTableFactroy_CPP_Tail();


void writeTableID_H_Head();
void writeTableID_H_Enum(std::string tablename);
void writeTableID_H_Tail();

void writeTableFieldID_H_Head();
void writeTableFieldID_H_Enum(std::string tablename, MYSQL_RES* m_res);
void writeTableFieldID_H_Tail();

#endif



