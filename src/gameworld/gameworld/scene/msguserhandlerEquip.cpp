#include "messagehandler.h"
#include "scene/scene.h"
#include "obj/character/role.h"
#include "protocal/msgequipment.h"
#include "internalcomm.h"
#include "gamelog.h"
#include "equipment/equipmentmanager.h"
#include "equipment/equipmentfunction.h"
#include "equipment/stonemananger.hpp"
#include "global/offlineregister/spacemanager.hpp"
#include "scene/activityshadow/activityshadow.hpp"
#include "other/equipsuit/equipsuit.hpp"
#include "other/lifeskill/lifeskill.hpp"

void MessageHandler::OnGetEequipmentInfo(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
}

void MessageHandler::OnTakeOffEquipment(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSTakeOffEquipment *msgtakeoff = (Protocol::CSTakeOffEquipment *)msg;
	role->GetEquipmentManager()->TakeOff(msgtakeoff->index);
}

void MessageHandler::OnEquipStrengthen(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSEquipStrengthen *pst = (Protocol::CSEquipStrengthen *)msg;
	EquipFunction::EquipStrengthen(role, 0 != pst->is_puton, 0 != pst->select_bind_first, 0 != pst->is_auto_buy, pst->equip_index, 0 != pst->use_lucky_item, pst->flag);
}

void MessageHandler::OnEquipCompound(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSEquipCompound *pst = (Protocol::CSEquipCompound *)msg;
	EquipFunction::EquipCompound(role, pst->equip_index);
}

void MessageHandler::OnEquipUpEternity(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSEquipUpEternity *pro = (Protocol::CSEquipUpEternity *)msg;
	EquipFunction::EquipUpEternity(role, pro->equip_index, 0 != pro->is_auto_buy);
}

void MessageHandler::OnEquipUseEternityLevel(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSEquipUseEternityLevel *pro = (Protocol::CSEquipUseEternityLevel *)msg;
	EquipFunction::UseEternityLevel(role, pro->eternity_level);
}

void MessageHandler::OnRedColorEquipCompoundReq(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSRedColorEquipCompose *rcec = (Protocol::CSRedColorEquipCompose *)msg;

	EquipFunction::RedColorEquipCompose(role, rcec->stuff_knapsack_index_list, rcec->stuff_index_count, rcec->target_equipment_index);
}

void MessageHandler::OnEquipUpStar(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSEquipUpStar *pst = (Protocol::CSEquipUpStar *)msg;
	EquipFunction::EquipUpStar(role, pst->equip_index);
}

void MessageHandler::OnEquipUpLevel(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSEquipUpLevel *pst = (Protocol::CSEquipUpLevel *)msg;
	EquipFunction::EquipUpLevel(role, pst->equip_index1, pst->equip_index2, pst->equip_index3);
}

void MessageHandler::OnEquipInherit(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSEquipInherit *pst = (Protocol::CSEquipInherit *)msg;
	EquipFunction::EquipInherit(role, pst->equip_index1, pst->equip_index2, 0 != pst->is_puton1, 0 != pst->is_puton2, pst->inherit_type, pst->cost_type);
}

// void MessageHandler::OnEquipUpQuality(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
// {
// 	Protocol::CSEquipUpQuality *pst = (Protocol::CSEquipUpQuality *)msg;
// 	EquipFunction::EquipUpQuality(role, 0 != pst->is_puton, 0 != pst->select_bind_first, pst->equip_index);
// }

void MessageHandler::OnEquipRefine(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSEquipShenZhu *pst = (Protocol::CSEquipShenZhu *)msg;
	EquipFunction::EquipShenOP(role, 0 != pst->is_puton, 0 != pst->select_bind_first, pst->equip_index);
}

void MessageHandler::OnJianxinOperaReq(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
}

void MessageHandler::OnRoleChangeCamp(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSRoleChangeCamp *rcc = (Protocol::CSRoleChangeCamp *)msg;
	role->ChangeCamp(static_cast<int>(rcc->camp));
}

void MessageHandler::OnRoleChangeProf(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSChangeProfReq *rcp = (Protocol::CSChangeProfReq *)msg;
	role->ChangeProf(rcp->prof, rcp->sex);
}

void MessageHandler::OnRoleZhuanShen(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	role->ZhuanSheng();
}

void MessageHandler::OnRoleTransformExp(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSTransformExpToBottle *tetb = (Protocol::CSTransformExpToBottle *)msg;
	
	if (0 != tetb->is_query)
	{
		role->SendExpBottleInfo();
	}
	else 
	{
		role->TransformExp(tetb->seq, tetb->item_num);
	}
}

void MessageHandler::OnGetRoleSpaceMsgInfo(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSGetRoleSpaceMsgInfo *grsmi = (Protocol::CSGetRoleSpaceMsgInfo *)msg;
	SpaceManager::Instance().OnGetRoleSpaceMsgInfo(role, grsmi);
}

void MessageHandler::OnGetMillionaireInfo(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	if (ActivityShadow::Instance().IsActivtyOpen(ACTIVITY_TYPE_MILLIONAIRE))
	{
		role->SendMillionaireInfo();
	}
}

void MessageHandler::OnOperSpace(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSSpaceOper *so = (Protocol::CSSpaceOper *)msg;
	SpaceManager::Instance().OnOperSpace(role, so);
}

void MessageHandler::OnRemoveRecord(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSSpaceRemoveRecord *srr = (Protocol::CSSpaceRemoveRecord *)msg;
	SpaceManager::Instance().OnRemoveRecord(role, srr);
}

void MessageHandler::OnLifeSkillOpera(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSLifeSkillOpera *cmd = (Protocol::CSLifeSkillOpera *)msg;
	if (Protocol::LIFE_SKILL_OPERAT_TYPE_REQ_INFO == cmd->operat_type)
	{
		role->GetLifeSkillMgr()->SyncLifeSkillInfo();
	}
	else if (Protocol::LIFE_SKILL_OPERAT_TYPE_UPLEVEL == cmd->operat_type)
	{
		role->GetLifeSkillMgr()->UpLevelSkill(cmd->param1);
	}
	else if (Protocol::LIFE_SKILL_OPERAT_TYPE_MAKE == cmd->operat_type)
	{
		role->GetLifeSkillMgr()->Make(cmd->param1);
	}
}

void MessageHandler::OnStoneUpLevel(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSStoneUplevel *pst = (Protocol::CSStoneUplevel *)msg;
	role->GetStoneManager()->Uplevelstone(pst->equip_part, pst->stone_slot, pst->uplevel_type);	
}

void MessageHandler::OnStoneInlay(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSStoneInlay *pst = (Protocol::CSStoneInlay *)msg;
	if (1 == pst->is_inlay)
	{
		if (pst->stone_slot >= MAX_STONE_COUNT) // 特殊宝石
			role->GetStoneManager()->InlaySpecialStone(pst->equip_part, pst->stone_slot, pst->index_in_bag);
		else	// 普通宝石
			role->GetStoneManager()->InlayStone(pst->equip_part, pst->stone_slot, pst->index_in_bag);
	}
	else
	{
		if (pst->stone_slot >= MAX_STONE_COUNT) // 特殊宝石
			role->GetStoneManager()->UnInlaySpecialStone(pst->equip_part, pst->stone_slot);
		else	// 普通宝石
			role->GetStoneManager()->UnInlayStone(pst->equip_part, pst->stone_slot);
	}
}

void MessageHandler::OnReqStoneInfo(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	if (NULL == role) return;
	role->GetStoneManager()->SendToClient(Protocol::SCStoneInfo::STONE_REASON_DEFAULT);
}

void MessageHandler::OnDuanzaoSuitReq(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSDuanzaoSuitReq *esr = (Protocol::CSDuanzaoSuitReq *)msg;

	role->GetEquipSuit()->OnSuitEquipOperate(esr->operate_type, esr->equip_index);
}

void MessageHandler::OnWash(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
}

void MessageHandler::OnShenbingInfoReq(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
}

void MessageHandler::OnShenbingComposeReq(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
}

void MessageHandler::OnShenbingOPReq(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
}

void MessageHandler::OnFulingReq(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSEquipFuling *cs_fulin = (Protocol::CSEquipFuling*)msg;
	
	EquipFunction::EquipFuling(role, cs_fulin->is_puton == 1, true, cs_fulin->equip_index);
}

void MessageHandler::OnEquipCrossEquipOpera(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSEquipCrossEquipOpera *eceo = (Protocol::CSEquipCrossEquipOpera *)msg;

	if (0 != eceo->is_puton)
	{
		role->GetEquipmentManager()->PutOnCrossEquip(eceo->grid_idx);
	}
	else
	{
		role->GetEquipmentManager()->TakeOffCrossEquip();
	}
}

void MessageHandler::OnColorEquipmentComposeOpera(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSColorEquipmentComposeReq *cecr = (Protocol::CSColorEquipmentComposeReq *)msg;
	EquipFunction::OnColorEquipmentCompose(role, cecr->target_equipment_id, cecr->stuff_knapsack_index_list, static_cast<short>(cecr->stuff_count));
}

void MessageHandler::OnEquipmentLianhunUplevel(const GSNetID &netid, Scene *scene, Role *role, ObjID obj_id, void *msg, int length)
{
	Protocol::CSEquipmentLianhunUplevel *elhu = (Protocol::CSEquipmentLianhunUplevel *)msg;

	EquipFunction::OnEquipUpLevelLianhun(role, elhu->equip_index, elhu->is_auto_buy);
}