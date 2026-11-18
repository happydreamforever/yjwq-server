#ifndef __LIEMING_MANAGER_H__
#define __LIEMING_MANAGER_H__

#include "servercommon/liemingdef.hpp"
#include "obj/character/attribute.hpp"
#include "protocal/msglieming.h"

class Role;

class LieMingManager
{
public:
	LieMingManager();
	~LieMingManager();

	void SetRole(Role *role) { m_role = role; }
	void Init(Role *role, const LieMingParam &lieming_param, const LieMingHunshouBagParam &hunshou_bag);
	void GetInitParam(LieMingParam *lieming_param, LieMingHunshouBagParam *bag_param);
	void GeiInitLieMingParam(LieMingParam *lieming_param);

// 	void AddHunli(int hunli);
// 	int GetHunli() { return m_bag_param.hunli; };

	void ReCalcAttr(CharIntAttrs &base_add, bool is_recalc);

	void OnFuhun(int slot_idx, int grid_idx);
	void OnTakeoffFuhun(int slot_idx);
	void OnFuhunAddExp(int slot_idx, int target_level);

	bool AddHunshou(int hunshou_id);
	int Chouhun(bool notify_client, int chouhun_type, int *result_color);
	bool SuperChouhun();
	void BatchChouhun();
	void SpecialBatchChouhun();
	void PutHunshouBag(int pool_idx, bool is_notice = true);
	void OnOnekeyPutHunshouBag();
	void OnChouhunPoolConverToExp();
	void OnChouhunPoolSingleItemConverToExp(int pool_idx);
	void OnChouhunBagSingleItemConverToExp(int bag_idx);
	void OnHunshouBagMerge();
	void OneHunshouExchange(short source_index, short dest_index);
	void OnBatchHunshouExchange(Protocol::CSLieMingExchangeList *lmel);

	void SendEquipInfo(int notify_reason = 0);
	void SendBagInfo(int notify_reason = 0);
	void ActiveMinggeSolt(int slot_index);

	void GmAddHunshouExp(int exp);

	int GetSatisfyMagicalPreciousCount(int order);

protected:

	int GetBagFreeSlot();

	Role *m_role;
	LieMingParam m_param;
	LieMingHunshouBagParam m_bag_param;

	int m_liehun_pool_hunshou_count;

	CharIntAttrs m_attrs_add;												
};

#endif

