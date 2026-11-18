#ifndef __RAND_ACTIVITY_APPEARANCE_RANK_HPP__
#define __RAND_ACTIVITY_APPEARANCE_RANK_HPP__

#include "global/randactivity/randactivity.hpp"
#include "servercommon/activitydef.hpp"

class RandActivitySpecialAppearanceRank : public RandActivity
{

public:
	RandActivitySpecialAppearanceRank(RandActivityManager *rand_activity_manager);
	virtual ~RandActivitySpecialAppearanceRank();

	virtual void Init(const RandActivityData &data);
	virtual void GetInitParam(RandActivityData *data);

	virtual void OnSpecialActivityStatusChange(int from_status, int to_status);

	void UpdateRankUser(Role *role, int change_num);
	int GetRankList(RASpecialAppearacePlayerRankInfo rank_list[RA_SPECIAL_APPEARANCE_RANK_MAX_COUNT]);
	void CheckGiveRankReward();

private:
	struct ActivityParam
	{
		ActivityParam()
		{
			this->Reset();
		}

		void Reset()
		{
			rank_count = 0;
			memset(rank_data, 0, sizeof(rank_data));
		}

		int rank_count;
		RASpecialAppearacePlayerRankData rank_data[RA_SPECIAL_APPEARANCE_PASSIVE_RANK_MAX_COUNT];
	};

	ActivityParam m_param;
};

#endif

