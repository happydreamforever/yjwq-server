#ifndef __RESTCONFIG_HPP__
#define __RESTCONFIG_HPP__

#include "servercommon/servercommon.h"
#include "servercommon/configbase.h"

class RestConfig : public ConfigBase
{
public:
	RestConfig();
	~RestConfig();

	bool Init(const std::string &path, std::string *err);

	bool GetRestReward(int level, long long *exp, int *xianhun = NULL, int *yuanli = NULL, int *mojing = NULL);

private:
	struct RewardItem
	{
		RewardItem() : exp(0), xianhun(0), yuanli(0), mojing(0){}

		bool Invalid() { return (0 == exp && 0 == xianhun && 0 == yuanli && 0 == mojing);}

		int exp;
		int xianhun;
		int yuanli;
		int mojing;
	};

	RewardItem m_reward[MAX_ROLE_LEVEL + 1];
};

#endif // __RESTCONFIG_H__

