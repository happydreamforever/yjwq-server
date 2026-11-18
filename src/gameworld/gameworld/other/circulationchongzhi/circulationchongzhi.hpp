#ifndef __CIRCULATION_CHONGZHI_HPP__
#define __CIRCULATION_CHONGZHI_HPP__

class Role;

class CirculationChongzhi
{
public:
	static CirculationChongzhi & Instance();

	void OnDayChange(Role *role);

	void OnRACirculationChongzhiOperaReq(Role *role, int opera_type);						// 循环充值活动请求
	void OnAddchongzhi(Role *role, int chongzhi_gold);
	void SendCirculationChongzhiInfo(Role *role);
	void OnCirculationChongzhiFetchReward(Role *role);

private:
	CirculationChongzhi();
	~CirculationChongzhi();
};

#endif// __CIRCULATION_CHONGZHI_HPP__