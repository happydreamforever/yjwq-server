#ifndef CONFIGCOMMON_H
#define CONFIGCOMMON_H

#include <cstring>
#include <string>
#include <sstream>
#include <stdlib.h> 
#include <iostream>

// 将字符串转成基础数据类型,非基础类型需显示定义
template<class T>
inline bool StringToBaseType(const char * str, T& val)
{
	std::istringstream stream;
	stream.str(str);
	if (stream >> val)
	{
		return true;
	}
	return false;
}

template<class T>
inline bool StringToBaseType(const std::string& str, T& val)
{
	std::istringstream stream;
	stream.str(str);
	if (stream >> val)
	{
		return true;
	}
	return false;
}

#define LOAD_CHILD_ELEMENT_CONFIG(PARENT_ELEMENT, CHILD_NAME, FUNC)\
	TiXmlElement *CHILD_NAME_##element = PARENT_ELEMENT->FirstChildElement(#CHILD_NAME);\
	if (nullptr == CHILD_NAME_##element)\
	{\
		*err = path + " xml no [" #CHILD_NAME "] node";\
		return false;\
	}\
	iRet  = FUNC(CHILD_NAME_##element);\
	if (iRet)\
	{\
		sprintf(err_info, "%s %s failed: %d.\n", path.c_str(), #FUNC, iRet);\
		*err = err_info;\
		return false;\
	}

#define TEMPLATE_SPECIALIZATION_STRING(VAL_TYPE, FUNCTION) template<>\
inline bool StringToBaseType(const std::string &str, VAL_TYPE& val)\
{\
	if (str.size() > 0) {\
          val = static_cast<VAL_TYPE>(FUNCTION(str.c_str()));       \
		return true;\
	}\
	return false;\
}\

#define TEMPLATE_SPECIALIZATION_CHAR(VAL_TYPE, FUNCTION) template<>\
inline bool StringToBaseType(const char * str, VAL_TYPE& val)\
{\
	if (strlen(str) > 0) {\
		val = static_cast<VAL_TYPE>(FUNCTION(str));\
		return true;\
	}\
	return false;\
}\


template<>
inline bool StringToBaseType(const char * str, bool& val)
{
	if (strlen(str) > 0) {
		val = (atoi(str) > 0);
		return true;
	}
	return false;
}

template<>
inline bool StringToBaseType(const char * str, std::string& val)
{
	if (strlen(str) > 0) {
		val = str;
		return true;
	}
	return false;
}

// bool 的特化，强转会有警告，所以直接这样写
template<>
inline bool StringToBaseType(const std::string& str, bool& val)
{
	if (str.size() > 0) {
          val = (atoi(str.c_str()) > 0);
		return true;
	}
	return false;
}
template<>
inline bool StringToBaseType(const std::string& str, std::string& val)
{
	if (str.size() > 0) {
		val = str;
		return true;
	}
	return false;
}

//TEMPLATE_SPECIALIZATION_STRING(bool, stoi)
TEMPLATE_SPECIALIZATION_STRING(unsigned int, atoi)
TEMPLATE_SPECIALIZATION_STRING(int, atoi)
TEMPLATE_SPECIALIZATION_STRING(unsigned short, atoi)
TEMPLATE_SPECIALIZATION_STRING(short, atoi)
TEMPLATE_SPECIALIZATION_STRING(unsigned char, atoi)
TEMPLATE_SPECIALIZATION_STRING(char, atoi)
TEMPLATE_SPECIALIZATION_STRING(unsigned long, atol)
TEMPLATE_SPECIALIZATION_STRING(long, atol)
TEMPLATE_SPECIALIZATION_STRING(unsigned long long, atoll)
TEMPLATE_SPECIALIZATION_STRING(long long, atoll)
TEMPLATE_SPECIALIZATION_STRING(double, atof)
TEMPLATE_SPECIALIZATION_STRING(float, atof)

//TEMPLATE_SPECIALIZATION_CHAR(bool, atoi)
TEMPLATE_SPECIALIZATION_CHAR(unsigned int, atoi)
TEMPLATE_SPECIALIZATION_CHAR(int, atoi)
TEMPLATE_SPECIALIZATION_CHAR(unsigned short, atoi)
TEMPLATE_SPECIALIZATION_CHAR(short, atoi)
TEMPLATE_SPECIALIZATION_CHAR(unsigned char, atoi)
TEMPLATE_SPECIALIZATION_CHAR(char, atoi)
TEMPLATE_SPECIALIZATION_CHAR(unsigned long, atol)
TEMPLATE_SPECIALIZATION_CHAR(long, atol)
TEMPLATE_SPECIALIZATION_CHAR(unsigned long long, atoll)
TEMPLATE_SPECIALIZATION_CHAR(long long, atoll)
TEMPLATE_SPECIALIZATION_CHAR(double, atof)
TEMPLATE_SPECIALIZATION_CHAR(float, atof)

// 将基础数据类型转成字符串,非基础类型需显示定义
template<class T>
bool BaseTypeToString(const T& src, std::string& tar)
{
	std::ostringstream stream;
	if (stream<<src)
	{
		tar = stream.str();
		return true;
	}
	return false;
}

#include "common/tinyxml/tinyxml.h"

// 读写element的子节点name的值，不适用多个同名子节点
// <element>
//		……
//		<name>s_val</name>
//		……
// </element>
template<class T>
static bool GetSubNodeValue(TiXmlElement *element, const char *name, T& val)
{
	if (!element) return false;
	TiXmlElement *TmpElement = element->FirstChildElement(name);
	return GetNodeValue(TmpElement, val);
}
template<class T>
static bool GetSubNodeValue(TiXmlElement *element, const std::string& name, T& val)
{	
	return GetSubNodeValue(element, name.c_str(), val);
}

template<class T>
static bool SetSubNodeValue(TiXmlElement *element, const std::string& name, T& val)
{
	if (!element) return false;
	TiXmlElement *TmpElement = element->FirstChildElement(name.c_str());
	return SetNodeValue(TmpElement, val);
}

// 读写如下节点element的值,不支持形如<element/>的空值
// <element>s_val</element>
template<class T>
static bool GetNodeValue(TiXmlElement *element, T& val)
{
	if (!element || !element->FirstChild() || !StringToBaseType(element->FirstChild()->ValueStr(), val))
	{
		return false;
	}
	return true;
}
template<class T>
static bool SetNodeValue(TiXmlElement *element, T& val)
{
	std::string value;
	if (!element || !element->FirstChild() || !BaseTypeToString(val,value))
	{
		return false;
	}
	element->FirstChild()->SetValue(value);
	return true;
}




// 对应至少一个子节点的xml结构
// <Element>
//		<node_0>value</node_0>
//		<node_1>value</node_1>
//		<node_2>value</node_2>
//		……
//		<Element>……</Element>
// </Element>
class ConfigElementBase
{
public:
	ConfigElementBase():m_element(0) {}
	virtual ~ConfigElementBase() {}

	void SetElement(TiXmlElement *element) { m_element = element; }

	// 供子类列表中获取偏移地址
	virtual ConfigElementBase* offset() = 0;
	// 将子节点读到相应成员数据中
	virtual bool read() = 0;
	// 将成员数据写入文件
	virtual bool write() = 0;

protected:
	// 获取子节点的值,不适用有多个同名子节点的情况
	template<class T>
	bool GetValue(const char *name, T* value)
	{
		if (m_element == 0) return false;
		return GetSubNodeValue(m_element, name, *value);
	}
	bool GetValue(const char *name, ConfigElementBase* value)
	{
		if (m_element == 0) return false;
		value->SetElement(m_element->FirstChildElement(name));
		return value->read();
	}

	// 获取子节点的值,适用有多个同名子节点的情况,与数组对应
	template<class T>
	bool GetListValue(const char *name, T* list_value, int& list_len, int list_max_len)
	{
		list_len = 0;
		if (m_element == 0)
		{
			return false;
		}
		TiXmlElement *tmp_element = m_element->FirstChildElement(name);
		for ( ;list_len < list_max_len && tmp_element != 0; ++list_len, ++list_value, tmp_element = tmp_element->NextSiblingElement(name))
		{
			if (!GetNodeValue(tmp_element, *list_value)) return false;
		}
		return true;
	}
	bool GetListValue(const char *name, ConfigElementBase* list_value, int& list_len, int list_max_len)
	{
		list_len = 0;
		if (m_element == 0)
		{
			return false;
		}
		TiXmlElement *tmp_element = m_element->FirstChildElement(name);
		for ( ;list_len < list_max_len && tmp_element != 0; ++list_len)
		{
			list_value->SetElement(tmp_element);
			if (!list_value->read())return false;
			list_value = list_value->offset();
			tmp_element = tmp_element->NextSiblingElement(name);
		}
		return true;
	}

	// 设置子节点的值,不适用有多个同名子节点的情况
	template<class T>
	bool SetValue(const char *name, T* value)
	{
		if (m_element == 0) return false;

		TiXmlElement * tmp_element = m_element->FirstChildElement(name);
		if (!tmp_element)
		{
			TiXmlElement insert_node(name);
			tmp_element = (TiXmlElement *)m_element->InsertEndChild(insert_node);
		}
		if (!tmp_element->FirstChild())
		{
			std::string tmp_value;
			BaseTypeToString(*value, tmp_value);
			TiXmlText sub_node(tmp_value);
			tmp_element->InsertEndChild(sub_node);
			return true;
		}
		return SetSubNodeValue(m_element, name, *value);
	}
	bool SetValue(const char *name, ConfigElementBase* value)
	{
		if (m_element == 0) return false;
		TiXmlElement * tmp_element = m_element->FirstChildElement(name);
		if (!tmp_element)
		{
			TiXmlElement insert_node(name);
			m_element->InsertEndChild(insert_node);
			tmp_element = m_element->FirstChildElement(name);
		}
		value->SetElement(tmp_element);
		return value->write();
	}

	// 设置子节点的值,适用有多个同名子节点的情况,与数组对应
	template<class T>
	bool SetListValue(const char *name, T* list_value, int list_len)
	{
		if (m_element == 0 || list_len < 0)
		{
			return false;
		}
		TiXmlElement *tmp_element = m_element->FirstChildElement(name);
		for(int i=0;i<list_len;++i,++list_value)
		{
			if (!tmp_element)
			{
				TiXmlElement insert_node(name);
				tmp_element = (TiXmlElement *)m_element->InsertEndChild(insert_node);
			}
			if (!tmp_element->FirstChild())
			{
				std::string tmp_value;
				BaseTypeToString(*list_value, tmp_value);
				TiXmlText sub_node(tmp_value);
				tmp_element->InsertEndChild(sub_node);
			}
			else
			{
				if (!SetNodeValue(tmp_element, *list_value)) return false;
			}
			tmp_element = tmp_element->NextSiblingElement(name);
		}
		while(tmp_element)
		{
			TiXmlElement *to_remove = tmp_element;
			tmp_element = tmp_element->NextSiblingElement(name);
			m_element->RemoveChild(to_remove);
		};
		return true;
	}
	bool SetListValue(const char *name, ConfigElementBase* list_value, int list_len)
	{
		if (m_element == 0 || list_len < 0)
		{
			return false;
		}
		TiXmlElement *tmp_element = m_element->FirstChildElement(name);
		for(int i=0;i<list_len;++i)
		{
			if (!tmp_element)
			{
				TiXmlElement insert_node(name);
				tmp_element = (TiXmlElement *)m_element->InsertEndChild(insert_node);
			}

			list_value->SetElement(tmp_element);
			if (!list_value->write()) return false;

			list_value= list_value->offset();
			tmp_element = tmp_element->NextSiblingElement(name);
		}
		while(tmp_element)
		{
			TiXmlElement *to_remove = tmp_element;
			tmp_element = tmp_element->NextSiblingElement(name);
			m_element->RemoveChild(to_remove);
		};
		return true;
	}


	// 至少有一个节点的xml结构
	TiXmlElement *m_element;

private:
};



struct AttrConfig
{
	AttrConfig() : maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), constant_zengshang(0), constant_mianshang(0) {}

	int maxhp;
	int gongji;
	int fangyu;
	int mingzhong;
	int shanbi;
	int baoji;
	int jianren;
	int constant_zengshang;
	int constant_mianshang;

	int ReadConfig(TiXmlElement *data_element)
	{
		if (GetSubNodeValue(data_element, "maxhp", maxhp) && maxhp < 0)
		{
			return -101;
		}
		if (GetSubNodeValue(data_element, "gongji", gongji) && gongji < 0)
		{
			return -102;
		}
		if (GetSubNodeValue(data_element, "fangyu", fangyu) && fangyu < 0)
		{
			return -103;
		}
		if (GetSubNodeValue(data_element, "mingzhong", mingzhong) && mingzhong < 0)
		{
			return -104;
		}
		if (GetSubNodeValue(data_element, "shanbi", shanbi) && shanbi < 0)
		{
			return -105;
		}
		if (GetSubNodeValue(data_element, "baoji", baoji) && baoji < 0)
		{
			return -106;
		}
		if (GetSubNodeValue(data_element, "jianren", jianren) && jianren < 0)
		{
			return -107;
		}

		if (GetSubNodeValue(data_element, "constant_zengshang", constant_zengshang) && constant_zengshang < 0)
		{
			return -108;
		}

		if (GetSubNodeValue(data_element, "constant_mianshang", constant_mianshang) && constant_mianshang < 0)
		{
			return -109;
		}

		return 0;
	}

	void Reset()
	{
		this->maxhp = 0;
		this->gongji = 0;
		this->fangyu = 0;
		this->mingzhong = 0;
		this->shanbi = 0;
		this->baoji = 0;
		this->jianren = 0;
		this->constant_zengshang = 0;
		this->constant_mianshang = 0;
	}

};


namespace globalconfig
{

#define CONFIG_INIT(config_struct, config_name) \
	CurrElement = RootElement->FirstChildElement(config_name);\
	if (!config_struct.InitConfig(configname, err, CurrElement, config_name)) return false;

#define START_CHECK_NODE \
	char errinfo[512] = {0};\
	char nodeinfo[64] = {0};\
	F_STRNCPY(nodeinfo, config_name, sizeof(nodeinfo));\
	if (NULL == node)\
	{\
		sprintf(errinfo, "%s: xml node error in [config->%s].\ncannot find node.", file_name.c_str(), config_name);\
		*err = errinfo;\
		return false;\
	}\
	TiXmlElement *sub_node = node->FirstChildElement("data");\
	if (NULL == sub_node)\
	{\
		sprintf(errinfo, "%s: xml node error in [config->%s] cannot find node.", file_name.c_str(), config_name);\
		*err = errinfo;\
		return false;\
	}


#define GET_NODE_DATA(mem, str, can_be_zero)\
	if (!GetSubNodeValue(sub_node, str, mem) || mem < 0)\
	{\
		sprintf(errinfo, "%s: xml node error in [config->%s].%s", file_name.c_str(), nodeinfo, str);\
		*err = errinfo;\
		return false;\
	}\
	if (!can_be_zero && 0 == mem)\
	{\
		sprintf(errinfo, "%s: xml node error in [config->%s].%s", file_name.c_str(), nodeinfo, str);\
		*err = errinfo;\
		return false;\
	}

#define GET_UNSIGNED_NODE_DATA(mem, str, can_be_zero)\
	if (!GetSubNodeValue(sub_node, str, mem))\
	{\
		sprintf(errinfo, "%s: xml node error in [config->%s].%s", file_name.c_str(), nodeinfo, str);\
		*err = errinfo;\
		return false;\
	}\
	if (!can_be_zero && 0 == mem)\
	{\
		sprintf(errinfo, "%s: xml node error in [config->%s].%s", file_name.c_str(), nodeinfo, str);\
		*err = errinfo;\
		return false;\
	}

#define CHECK_SENTENCE(sentence, str)\
	if (sentence)\
	{\
		sprintf(errinfo, "%s: xml node error in [config->%s] %s", file_name.c_str(), nodeinfo, str);\
		*err = errinfo;\
		return false;\
	}\


#define GET_NEXT_NODE \
	sub_node = sub_node->NextSiblingElement("data");\
	if (NULL == sub_node) break;

#define PRE_LOAD_CONFIG \
	char errinfo[1024] = {0};\
	TiXmlDocument document;\
	if (configname == "" || !document.LoadFile(configname))\
	{\
	sprintf(errinfo,"Load config [%s] Error.%s", configname.c_str(), document.ErrorDesc());\
	*err = errinfo;\
	return false;\
}\
	TiXmlElement *RootElement = document.RootElement();\
	if (NULL == RootElement)\
	{\
	sprintf(errinfo,"Load config [%s] Error.cannot find root node.", configname.c_str());\
	*err = errinfo;\
	return false;\
}\
	int iRet = 0;

#define LOAD_CONFIG(element_name, init_func)\
	{\
		TiXmlElement *root_element = RootElement->FirstChildElement(element_name);\
		if (NULL == root_element)\
		{\
		*err = configname + ": no [" element_name "].";\
		return false;\
		}\
		iRet = this->init_func(root_element);\
		if (iRet)\
		{\
		sprintf(errinfo,"%s: %s failed %d", configname.c_str(), #init_func, iRet);\
		*err = errinfo;\
		return false;\
		}\
	}

}

#endif

