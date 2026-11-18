#ifndef __MAGICAL_PRECIOUS_H__
#define __MAGICAL_PRECIOUS_H__

#include "servercommon/magicalpreciousdef.hpp"

class Role;

class MagicalPrecious
{
public:

	MagicalPrecious();
	~MagicalPrecious();

	void SetRole(Role *role) { m_role = role; }

	void Init(Role *role, const MagicalPreciousParam &param);
	void GetInitParam(MagicalPreciousParam *param);

	void Update(unsigned int now_second);
	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);

	void OnRoleLevelChange(int level);

	void FetchMagicalPreciousReward(int reward_index, int chapter);
	void FetchPreciousChapterReward(int chapter);

	bool IsFetchReward(int reward_index, int chapter);
	bool IsFinish();
	bool SetFetchRewardFlag(int reward_index, int chapter);

	void SendMagicalPreciousAllInfo();
	void SendMagicalPreciousChapterInfo(int chapter);
	void SendMagicalPreciousConditionChange(int condition_type);
	void AddConditionTimes(int condition_type, int add_times);

private:

	Role *m_role;
	MagicalPreciousParam m_param;

	static const int FINISH_CHAPTER_ID = -2;
};

#endif
