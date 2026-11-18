#ifndef __GREATE_SOLDIER_HPP__
#define __GREATE_SOLDIER_HPP__

#include "servercommon/greatesoldierdef.hpp"
#include "greatesoldier_skill.hpp"
#include "engineadapter.h"
#include "obj/character/attribute.hpp"

#define GREATE_SOLDIER(role) role->GetOtherMgr()->GetGreateSoldier()

// 设置、判断、清除标记位，bit取值范围：[0, 64)
#define SET_BIT(flag, bit) ((flag) |= (UInt64)1 << (bit))
#define IS_BIT_SET(flag, bit) (((flag) & ((UInt64)1 << (bit))) != 0)
#define CLEAR_BIT(flag, bit) ((flag) &= ~((UInt64)1 << (bit)))

class Role;

class GreateSoldier
{
	friend class GreateSoldierSkill;
public:
	GreateSoldier() : m_role(nullptr), m_other_capability(0), m_zuhe_flag(0), m_bianshen_cd_reduce_s(0) {}
	~GreateSoldier() {}

	void SetRole(Role *role) { m_role = role; }
	void InitParam(const GreateSoldierParam &param);
	void GetInitParam(GreateSoldierParam *param) { *param = m_param; }
	void OnRoleLogin(unsigned int last_logout_time);
	void OnRoleLogout();
	void ReCalcAttr(CharIntAttrs &base_add, bool is_recalc);

	void Update(time_t now_second, unsigned long interval);
	void OnDayChange(UInt32 old_dayid, UInt32 now_dayid);

	GreateSoldierParam & GetParam() { return m_param; }

	bool OnGradeUp(int seq);								// 进阶请求
	bool OnLevelUp(int seq, short is_auto_buy = 0);			// 升级请求
	bool OnGuangwuLevelUp(int seq);							// 光武属性丹升级请求
	bool OnFazhenLevelUp(int seq);							// 法阵属性丹升级请求
	void OnBianshen();										// 变身请求
	void OnSetMainSlot(int seq);							// 出战

	//----------------------------------------------
	// 目标相关
	//----------------------------------------------
	void CheckSystemOpenTimestamp();
	void CheckOpenSystem();
	bool IsActiveSpecialImg(int special_img_id);			// 是否激活特殊形象
	void OnActiveSpecialImg(int special_img_id);			// 激活特殊形象
	void OnFetchSpecialImgReward(int special_img_id);		// 拿取特殊形象奖励
	void OnBuySpecialImg(int special_img_id);				// 购买特殊形象
	void OnUplevelSpecialImg(int special_img_id);			// 特殊形象升级
	void UseSpecialImg(int special_img_id);					// 使用/取消特殊形象 
	void OnBuySmallGoal();									// 购买小目标奖励
	void OnFetchSmallGoalReward();							// 拿取小目标奖励
	void CheckSpecialImgCanActive();						// 检查特殊形象激活
	void CheckSmallGoalActive();							// 检查小目标

	void SendAllInfo();

	bool IsBianshenStatus() { return m_param.other_param.cur_used_seq >= 0; }
	UInt32 GetBianshenRemainingTime();				// 获取变身剩余时间
	void AddBianshenCDReduce(int reduce_s, UInt16 skill_id);	// 缩减变身CD
	void ClearBianshenCDReduce(UInt16 skill_id);	// 取消缩减变身CD

	const int GetSlotLevel(const int slot_seq);			// 获取槽位等级

	bool IsActive(int seq);							// 是否激活名将
	void UnActive(int seq);

	void GmClearBianshenCD();						// 清楚变身cd

	int GetGreateSoldierGrade(int seq);

	void CheckActiveSkill();

	const int GetActiveGreateSoldierCount();

private:
	void SendItemInfo(int seq = -1);				// 发送名将信息，seq为-1则全发
	void SendOtherInfo();							// 发送其他信息
	void SendSlotInfo();							// 发送将位信息

	void CheckZuheFlag();							// 检查组合标记
	
private:
	Role *m_role;
	GreateSoldierParam m_param;
	CharIntAttrs m_attrs_add;
	int m_other_capability;

	UInt32 m_zuhe_flag;								// 激活的组合标记
	GreateSoldierSkill m_skill;						// 名将技能

	int m_bianshen_cd_reduce_s;						// 变身CD缩短时间
	std::map<UInt16, int> m_bianshen_cd_reduce_skillid;	// 已使变身CD缩短的Skill ID -> reduce time
};

//-------------------------------------------------------------------------------------------

inline UInt32 GreateSoldier::GetBianshenRemainingTime()
{
	if (m_param.other_param.bianshen_end_timestamp < (UInt32)(EngineAdapter::Instance().Time()))
	{
		return 0;
	}
	else
	{
		auto remaining_time = m_param.other_param.bianshen_end_timestamp - (UInt32)(EngineAdapter::Instance().Time());
		return remaining_time;
	}
}

//-------------------------------------------------------------------------------------------

#endif // __GREATE_SOLDIER_HPP__