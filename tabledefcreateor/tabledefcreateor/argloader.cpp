#include <iostream>
#include <string>
#include <istream>
#include <algorithm>
#include <vector>


#include "argloader.h"

using namespace std;

ArgLoader::ArgLoader(void)
{
}

ArgLoader::~ArgLoader(void)
{
}



bool ArgLoader::Parse(int argc,char* argv[])
{
	string key = "pgmname";

	string val = argv[0];
	m_Data[key].push_back(val);

	for (int i = 1 ; i < argc; ++i)
	{
		string str = argv[i];
		if (str.size() == 0)
		{
			continue;
		}

		if (str[0] == '-')
		{
			if (str.size() < 2)
			{
				continue;
			}

			key = str.substr(1);
			ToLower(key);
	
			m_Data[key] = std::vector<std::string>();
		}
		else
		{
			val = str;
			m_Data[key].push_back(val);
		}
	}


	return true;
}

char mytolower(char c)
{
	return tolower(c);
}

void ArgLoader::ToLower(string & str)
{
	transform(str.begin(), str.end(), str.begin(), mytolower);

}

bool ArgLoader::GetVal(string key, vector<string>& valVec)
{

 	ToLower(key);
 
 	ArgLoader::MapIter keyIter = m_Data.find(key);

 	if ( keyIter != m_Data.end())
 	{
 		//ÕÒµ½key
 		valVec.clear();
		valVec.insert(valVec.begin(), keyIter->second.begin(), keyIter->second.end());
 		return true;
 	}
	else
 	{
 		return false;
 	}
}

bool ArgLoader::IsExist(std::string key)
{
	ToLower(key);

	ArgLoader::MapIter keyIter = m_Data.find(key);
	return keyIter != m_Data.end();
}

