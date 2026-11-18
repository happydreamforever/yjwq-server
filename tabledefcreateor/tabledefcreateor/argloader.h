#pragma once

#include <map>
#include <string>
#include <vector>
#include <sstream>





//使用方法，一开始先parse
//然后传入相应类型的vector，获得所有val，获得的val 的类型由vector<T>的T 决定
class ArgLoader
{
	typedef std::map<std::string,std::vector<std::string> > DataMap;
	typedef DataMap::iterator MapIter;

public:
	ArgLoader(void);
public:
	~ArgLoader(void);

public:
	bool Parse(int argc, char* argv[]);  //将原始的参数放入分析

	template <class T>
	bool GetVal(std::string key,std::vector<T>& valVec)
	{
		ToLower(key);

		ArgLoader::MapIter keyIter = m_Data.find(key);

		if ( keyIter != m_Data.end())
		{
			//找到key
			valVec.clear();
			for (std::vector<std::string>::iterator valIter = keyIter->second.begin(); valIter != keyIter->second.end(); ++ valIter )
			{
				//拷贝所有值并转型
				T val;	
				if ((std::istringstream(*valIter)>>val).fail())
				{
					return false;
				}
				valVec.push_back(val);
		
			}

			return true;
		}else
		{

			return false;
		}
	}

	bool GetVal(std::string key, std::vector<std::string>& valVec);

	bool IsExist(std::string key);

//#ifdef _DEBUG
//#include <iostream>
//	
//	void PrintAll()
//	{
//		for (MapIter iter = m_Data.begin(); iter != m_Data.end(); ++iter)
//		{
//			std::cout<<iter->first<<"::";
//			for (unsigned int i = 0 ; i < iter->second.size(); ++i)
//			{
//				std::cout<< iter->second[i]<<":";
//			}
//			std::cout<<std::endl;
//		}
//
//	}
//
//#endif

protected:
	void ToLower(std::string & str);
private:
	DataMap m_Data;

};
