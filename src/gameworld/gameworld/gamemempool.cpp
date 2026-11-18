#include "common/memory/mempool.h"

// obj部分
#include "obj/character/role.h"
#include "obj/character/monster.h"
#include "obj/character/battlefieldshenshi.hpp"
#include "obj/character/monsterhalo.hpp"
#include "obj/otherobj/fallingitem.h"
#include "obj/otherobj/scenearea.h"
#include "obj/otherobj/gatherobj.h"
#include "obj/otherobj/effectobj.h"
#include "obj/otherobj/trigger.h"
#include "obj/otherobj/bigcoinobj.hpp"
#include "obj/character/marryobj.hpp"
#include "obj/character/roleshadow.hpp"
#include "obj/otherobj/worldeventobj.h"
REGISTER_MEMPOOL(gamemempool, Role, 64, "Role")
REGISTER_MEMPOOL(gamemempool, Monster, 64, "Monster")
REGISTER_MEMPOOL(gamemempool, FallingItem, 64, "FallingItem")
REGISTER_MEMPOOL(gamemempool, SceneArea, 16, "SceneArea")
REGISTER_MEMPOOL(gamemempool, GatherObj, 64, "GatherObj")
REGISTER_MEMPOOL(gamemempool, EffectObj, 64, "EffectObj")
REGISTER_MEMPOOL(gamemempool, Trigger, 64, "Trigger")
REGISTER_MEMPOOL(gamemempool, BigCoinObj, 64, "BigCoinObj")
REGISTER_MEMPOOL(gamemempool, BattleFieldShenShi, 64, "BattleFieldShenShi")
REGISTER_MEMPOOL(gamemempool, MonsterHalo, 64, "MonsterHalo")
REGISTER_MEMPOOL(gamemempool, MarryObj, 64, "MarryObj")
REGISTER_MEMPOOL(gamemempool, RoleShadow, 64, "RoleShadow")
REGISTER_MEMPOOL(gamemempool, WorldEventObj, 64, "WorldEventObj")

#include "other/role_module.hpp"
REGISTER_MEMPOOL(gamemempool, RoleModule, 64, "RoleModule")

// scene部分
#include "scene/scene.h"
#include "scene/generater/monstergenerater.h"
#include "scene/generater/gathergenerater.h"
#include "scene/changescenedelayer.h"
#include "monster/createmonsterdelayer.h"
#include "other/fb/towerdefendteamfunc.hpp"

REGISTER_MEMPOOL(gamemempool, Scene, 16, "Scene")
REGISTER_MEMPOOL(gamemempool, MonsterGenerater, 64, "MonsterGenerater")
REGISTER_MEMPOOL(gamemempool, GatherGenerater, 32, "GatherGenerater")
REGISTER_MEMPOOL(gamemempool, ChangeSceneDelayer, 32, "ChangeSceneDelayer")
REGISTER_MEMPOOL(gamemempool, CreateMonsterDelayer, 32, "CreateMonsterDelayer")
REGISTER_MEMPOOL(gamemempool, RealiveDelayer, 32, "RealiveDelayer")

// aoi部分
#include "scene/aoi/obseritem.h"
REGISTER_MEMPOOL(gamemempool, ObserItem, 64, "ObserItem")

// 装备部分
#include "equipment/equipment.h"
REGISTER_MEMPOOL(gamemempool, EquipmentParam, 64, "EquipmentParam")

// rmi 部分
#include "rmibackobjdef.h"
REGISTER_MEMPOOL(gamemempool, RMIRoleInitBackObjectImpl, 64, "RMIRoleInitBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIRoleSaveBackObjImplLocal, 64, "RMIRoleSaveBackObjImplLocal")
REGISTER_MEMPOOL(gamemempool, RMIRoleSaveBackObjImplRemote, 64, "RMIRoleSaveBackObjImplRemote")
REGISTER_MEMPOOL(gamemempool, RMIRoleSaveBackObjectImplRole, 64, "RMIRoleSaveBackObjectImplRole")
REGISTER_MEMPOOL(gamemempool, RMIGetGoldBackObjectImpl, 64, "RMIGetGoldBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIGetGoldBackObjectImplChange, 64, "RMIGetGoldBackObjectImplChange")
REGISTER_MEMPOOL(gamemempool, RMIChangeGoldBackObjectImpl, 64, "RMIChangeGoldBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIChangeGoldBackObjectImplErrorAdd, 64, "RMIChangeGoldBackObjectImplErrorAdd")
REGISTER_MEMPOOL(gamemempool, RMIRoleSaveStatusBackObjectImpl, 64, "RMIRoleSaveStatusBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIQueryNameExistBackObjectImpl, 64, "RMIQueryNameExistBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIResetNameBackObjectImpl, 64, "RMIResetNameBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIRoleQueryBackObjectImpl, 64, "RMIRoleQueryBackObjectImpl")

// NPC
#include "npc/npc.h"

REGISTER_MEMPOOL(gamemempool, NPC, 16, "NPC");

#include "effect/skilleffect/effectbuff.hpp"
#include "effect/skilleffect/effectcounter.hpp"
#include "effect/skilleffect/effectdoublehurt.hpp"
#include "effect/skilleffect/effecthpstore.hpp"
#include "effect/skilleffect/effecthurtdec.hpp"
#include "effect/skilleffect/effecthurtinc.hpp"
#include "effect/skilleffect/effectinterval.hpp"
#include "effect/skilleffect/effectmovespeed.hpp"
#include "effect/skilleffect/effectonce.hpp"
#include "effect/skilleffect/effectspecialstate.hpp"
#include "effect/skilleffect/effectbomb.hpp"
#include "effect/skilleffect/effectwudiprotect.hpp"
#include "effect/skilleffect/effectmodifyglobalcd.hpp"
#include "effect/skilleffect/effectreboundhurt.hpp"
#include "effect/skilleffect/effectrecoveronatked.hpp"
#include "effect/skilleffect/effectgradualhurt.hpp"
#include "effect/skilleffect/effectjuhuapig.hpp"
#include "effect/skilleffect/effectinvisible.hpp"
#include "effect/skilleffect/effectattrhurtrandinc.hpp"
#include "effect/skilleffect/effectbianshen.hpp"
#include "effect/skilleffect/effectmpnocost.hpp"
#include "effect/skilleffect/effectshenbing.hpp"
#include "effect/skilleffect/effectabsorbhp.hpp"
#include "effect/skilleffect/effectpercentbuff.hpp"
#include "effect/skilleffect/effectotherbuff.hpp"
#include "effect/skilleffect/effectattrcontainer.hpp"
#include "effect/skilleffect/effectfire.hpp"
#include "effect/skilleffect/effectdeadlyattack.hpp"
#include "effect/skilleffect/effecthspecialshield.hpp"
#include "effect/skilleffect/effectattrstore.hpp"
#include "effect/skilleffect/effectabsorbhpbeenattack.hpp"

REGISTER_MEMPOOL(gamemempool, EffectBuff, 16, "EffectBuff");
REGISTER_MEMPOOL(gamemempool, EffectCounter, 16, "EffectCounter");
REGISTER_MEMPOOL(gamemempool, EffectDoubleHurt, 16, "EffectDoubleHurt");
REGISTER_MEMPOOL(gamemempool, EffectHpStore, 16, "EffectHpStore");
REGISTER_MEMPOOL(gamemempool, EffectDecHurt, 16, "EffectDecHurt");
REGISTER_MEMPOOL(gamemempool, EffectIncHurt, 16, "EffectIncHurt");
REGISTER_MEMPOOL(gamemempool, EffectInterval, 16, "EffectInterval");
REGISTER_MEMPOOL(gamemempool, EffectMoveSpeed, 16, "EffectMoveSpeed");
REGISTER_MEMPOOL(gamemempool, EffectOnce, 16, "EffectOnce");
REGISTER_MEMPOOL(gamemempool, EffectSpecialState, 16, "EffectSpecialState");
REGISTER_MEMPOOL(gamemempool, EffectBomb, 16, "EffectBomb");
REGISTER_MEMPOOL(gamemempool, EffectWudiProtect, 16, "EffectWudiProtect");
REGISTER_MEMPOOL(gamemempool, EffectModifyGlobalCD, 16, "EffectModifyGlobalCD");
REGISTER_MEMPOOL(gamemempool, EffectReboundHurt, 16, "EffectReboundHurt");
REGISTER_MEMPOOL(gamemempool, EffectRecoverOnAtked, 16, "EffectRecoverOnAtked");
REGISTER_MEMPOOL(gamemempool, EffectGradualHurt, 16, "EffectGradualHurt");
REGISTER_MEMPOOL(gamemempool, EffectJuhuaPig, 16, "EffectJuhuaPig");
REGISTER_MEMPOOL(gamemempool, EffectInvisible, 16, "EffectInvisible");
REGISTER_MEMPOOL(gamemempool, EffectAttrRandIncHurt, 16, "EffectAttrRandIncHurt");
REGISTER_MEMPOOL(gamemempool, EffectBianshen, 16, "EffectBianshen");
REGISTER_MEMPOOL(gamemempool, EffectMPNoCost, 16, "EffectMPNoCost");
REGISTER_MEMPOOL(gamemempool, EffectShenbing, 16, "EffectShenbing");
REGISTER_MEMPOOL(gamemempool, EffectAbsorbHP, 16, "EffectAbsorbHP");
REGISTER_MEMPOOL(gamemempool, EffectPercentBuff, 16, "EffectPercentBuff");
REGISTER_MEMPOOL(gamemempool, EffectOtherBuff, 16, "EffectOtherBuff");
REGISTER_MEMPOOL(gamemempool, EffectAttrContainer, 16, "EffectAttrContainer");
REGISTER_MEMPOOL(gamemempool, EffectAttrStore, 16, "EffectAttrStore");
REGISTER_MEMPOOL(gamemempool, EffectFire, 16, "EffectFire");
REGISTER_MEMPOOL(gamemempool, EffectSpecialShield, 16, "EffectSpecialShield");
REGISTER_MEMPOOL(gamemempool, EffectDeadlyAttack, 16, "EffectDeadlyAttack");
REGISTER_MEMPOOL(gamemempool, EffectAbsorbHPBeenAttack, 16, "EffectAbsorbHPBeenAttack");

// 场景buff
#include "effect/sceneeffect/sceneeffect.hpp"
REGISTER_MEMPOOL(gamemempool, SceneEffectSpecialFaZhen, 16, "SceneEffectSpecialFaZhen");
REGISTER_MEMPOOL(gamemempool, SceneEffectHurt, 16, "SceneEffectHurt");
REGISTER_MEMPOOL(gamemempool, SceneEffectTowerDefendFaZhen, 16, "SceneEffectTowerDefendFaZhen");
REGISTER_MEMPOOL(gamemempool, SceneEffectFaZhen121, 16, "SceneEffectFaZhen121");
REGISTER_MEMPOOL(gamemempool, SceneEffectFaZhen421, 16, "SceneEffectFaZhen421");
REGISTER_MEMPOOL(gamemempool, SceneEffectClient, 16, "SceneEffectClient");

// ai部分
#include "ai/monsterai/monsteraistaticinitiative.hpp"
#include "ai/monsterai/monsteraiinitiative.hpp"
#include "ai/monsterai/monsteraifool.hpp"
#include "ai/monsterai/monsteraistatic.hpp"
#include "ai/monsterai/monsteraipassive.hpp"
#include "ai/monsterai/monsteraijustrun.hpp"
#include "ai/monsterai/monsteraijustflee.hpp"
#include "ai/monsterai/monsteraiaddmianshangbuff.hpp"
#include "ai/monsterai/monsteraiaddrecoverbuff.hpp"
REGISTER_MEMPOOL(gamemempool, MonsterAIStaticInitiative, 64, "MonsterAIStaticInitiative");
REGISTER_MEMPOOL(gamemempool, MonsterAIInitiative, 64, "MonsterAIInitiative")
REGISTER_MEMPOOL(gamemempool, MonsterAIFool, 64, "MonsterAIFool")
REGISTER_MEMPOOL(gamemempool, MonsterAIStatic, 64, "MonsterAIStatic");
REGISTER_MEMPOOL(gamemempool, MonsterAIPassive, 64, "MonsterAIPassive");
REGISTER_MEMPOOL(gamemempool, MonsterAIMoveAround, 64, "MonsterAIMoveAround");
REGISTER_MEMPOOL(gamemempool, MonsterAIJustRun, 64, "MonsterAIJustRun");
REGISTER_MEMPOOL(gamemempool, MonsterAIJustFlee, 64, "MonsterAIJustFlee");
REGISTER_MEMPOOL(gamemempool, MonsterAIAddMianshanBuff, 64, "MonsterAIAddMianshanBuff");
REGISTER_MEMPOOL(gamemempool, MonsterAIAddRecoverBuff, 64, "MonsterAIAddRecoverBugg");

#include "ai/monsterai/specialai/monsterailingshanxianqi.hpp"
#include "ai/monsterai/specialai/monsteraitowerdefendteam.hpp"
REGISTER_MEMPOOL(gamemempool, MonsterAILingShanXianQi, 64, "MonsterAILingShanXianQi");
REGISTER_MEMPOOL(gamemempool, MonsterAITowerDefendTeam, 64, "MonsterAITowerDefendTeam");

#include "ai/monsterai/specialai/monsteraiguildtowerdefendattack.hpp"
#include "ai/monsterai/specialai/monsteraiguildtowerdefendmt.hpp"
#include "ai/monsterai/specialai/monsteraiguildtowerdefendshouhu.hpp"
REGISTER_MEMPOOL(gamemempool, MonsterAIGuildTowerDefendAttack, 64, "MonsterAIGuildTowerDefendAttack");
REGISTER_MEMPOOL(gamemempool, MonsterAIGuildTowerDefendMT, 64, "MonsterAIGuildTowerDefendMT");
REGISTER_MEMPOOL(gamemempool, MonsterAIGuildTowerDefendShouHu, 64, "MonsterAIGuildTowerDefendShouHu");

#include "ai/monsterai/specialai/monsteraibattlefield.hpp"
#include "ai/monsterai/specialai/monsteraigongchengzhan.hpp"
#include "ai/monsterai/specialai/monsteraigterritorywartower.hpp"
REGISTER_MEMPOOL(gamemempool, MonsterAIBattleField, 64, "MonsterAIBattleField");
REGISTER_MEMPOOL(gamemempool, MonsterAIGongchengzhan, 64, "MonsterAIGongchengzhan");
REGISTER_MEMPOOL(gamemempool, MonsterAITerritoryWarTower, 64, "MonsterAITerritoryWar");

#include "ai/monsterai/specialai/monsteraicishacamp1.hpp"
#include "ai/monsterai/specialai/monsteraicishacamp2.hpp"
#include "ai/monsterai/specialai/monsteraicishacamp3.hpp"
REGISTER_MEMPOOL(gamemempool, MonsterAiCishaCamp1, 64, "MonsterAiCishaCamp1");
REGISTER_MEMPOOL(gamemempool, MonsterAiCishaCamp2, 64, "MonsterAiCishaCamp2");
REGISTER_MEMPOOL(gamemempool, MonsterAiCishaCamp3, 64, "MonsterAiCishaCamp3");

#include "ai/monsterai/specialai/monsteraixianmengzhanareaboss.hpp"
#include "ai/monsterai/specialai/monsteraixianmengzhanguardboss.hpp"
#include "ai/monsterai/specialai/monsteraixianmengzhandanyaoboss.hpp"
REGISTER_MEMPOOL(gamemempool, MonsterAIXianMengZhanAreaBoss, 64, "MonsterAIXianMengZhanAreaBoss");
REGISTER_MEMPOOL(gamemempool, MonsterAIXianMengZhanGuardBoss, 64, "MonsterAIXianMengZhanGuardBoss");
REGISTER_MEMPOOL(gamemempool, MonsterAIXianMengZhanDanYaoBoss, 64, "MonsterAIXianMengZhanDanYaoBoss");

#include "ai/monsterai/specialai/monsteraiguildfbenemy.hpp"
#include "ai/monsterai/specialai/monsteraiguildfbguard.hpp"
REGISTER_MEMPOOL(gamemempool, MonsterAIGuildFbGuard, 64, "MonsterAIGuildFbGuard");
REGISTER_MEMPOOL(gamemempool, MonsterAIGuildFbEnemy, 64, "MonsterAIGuildFbEnemy");

#include "ai/monsterai/specialai/monsteraicoin.hpp"
REGISTER_MEMPOOL(gamemempool, MonsterAICoin, 64, "MonsterAICoin");

#include "ai/monsterai/specialai/monsteraicrosspastureanimal.hpp"
REGISTER_MEMPOOL(gamemempool, MonsterAICrossPastureAnimal, 64, "MonsterAICrossPastureAnimal");

// 机器人AI
#include "ai/roleai/roleaifool.hpp"
#include "ai/roleai/roleaichallengefile.hpp"
#include "ai/roleai/roleaiworldevent.hpp"
#include "ai/roleai/roleairoleboss.hpp"
#include "ai/roleai/roleaicampdefend.hpp"
#include "ai/roleai/roleaielementfield.hpp"
#include "ai/roleai/roleairoleclone.hpp"
REGISTER_MEMPOOL(gamemempool, RoleAIFool, 64, "RoleAIFool");
REGISTER_MEMPOOL(gamemempool, RoleAIChallengefile, 64, "RoleAIChallengefile");
REGISTER_MEMPOOL(gamemempool, RoleAIWorldEvent, 64, "RoleAIWorldEvent");
REGISTER_MEMPOOL(gamemempool, RoleAIRoleBoss, 64, "RoleAIRoleBoss");
REGISTER_MEMPOOL(gamemempool, RoleAICampDefend, 64, "RoleAICampDefend");
REGISTER_MEMPOOL(gamemempool, RoleAIElementField, 64, "RoleAIElementField");
REGISTER_MEMPOOL(gamemempool, RoleAIRoleClone, 64, "RoleAIRoleClone");

// chat
#include "chat/channel.h"
REGISTER_MEMPOOL(gamemempool, Channel, 64, "Channel");

#include "chat/msgboarditem.h"
REGISTER_MEMPOOL(gamemempool, MsgBoardItem, 64, "MsgBoardItem");

// 邮件
#include "global/mail/mailitem.hpp"
#include "global/mail/usermail.hpp"
REGISTER_MEMPOOL(gamemempool, MailItem, 64, "MailItem");
REGISTER_MEMPOOL(gamemempool, UserMail, 64, "UserMail");

#include "global/team/team.hpp"
REGISTER_MEMPOOL(gamemempool, Team, 64, "Team");

#include "global/offlineregister/offlineregister.hpp"
REGISTER_MEMPOOL(gamemempool, OfflineRegister, 64, "OfflineRegister")

#include "global/guild/impl/guildmember.hpp"
REGISTER_MEMPOOL(gamemempool, GuildMember, 64, "GuildMember")

#include "global/guild/guild.hpp"
REGISTER_MEMPOOL(gamemempool, Guild, 64, "Guild")

#include "global/trade/publicsaleitem.hpp"
#include "global/trade/userpublicsale.hpp"
REGISTER_MEMPOOL(gamemempool, PublicSaleItem, 64, "PublicSaltItem")
REGISTER_MEMPOOL(gamemempool, UserPublicSale, 64, "UserPublicSale")

#include "global/rmibackobjdef.h"

//
REGISTER_MEMPOOL(gamemempool, RMISaveCampBackObjectImpl, 64, "RMISaveCampOfficialBackObjectImpl");
REGISTER_MEMPOOL(gamemempool, RMIInitCampBackObjectImpl, 64, "RMIInitCampBackObjectImpl");
//
REGISTER_MEMPOOL(gamemempool, RMISaveMailBackObjectImpl, 64, "RMISaveMailBackObjectImpl");
REGISTER_MEMPOOL(gamemempool, RMIInitMailsBackObjectImpl, 64, "RMIInitMailsBackObjectImpl");
REGISTER_MEMPOOL(gamemempool, RMIGetSystemMailsBackObjectImpl, 64, "RMIGetSystemMailsBackObjectImpl");
REGISTER_MEMPOOL(gamemempool, RMIRemoveSystemMailsBackObjectImpl, 64, "RMIRemoveSystemMailsBackObjectImpl");


REGISTER_MEMPOOL(gamemempool, RMIInitPersonRankBackObjectImpl, 64, " RMIInitPersonRankBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMISavePersonRankBackObjectImpl, 64, " RMISavePersonRankBackObjectImpl")

REGISTER_MEMPOOL(gamemempool, RMIInitTuodanBackObjectImpl, 64, " RMIInitTuodanBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMISaveTuodanBackObjectImpl, 64, " RMISaveTuodanBackObjectImpl")

REGISTER_MEMPOOL(gamemempool, RMIInitTeamRankBackObjectImpl, 64, " RMIInitTeamRankBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMISaveTeamRankBackObjectImpl, 64, " RMISaveTeamRankBackObjectImpl")

REGISTER_MEMPOOL(gamemempool, RMIInitWorldStatusBackObjectImpl, 64, " RMIInitWorldStatusBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMISaveWorldStatusBackObjectImpl, 64, " RMISaveWorldStatusBackObjectImpl")

REGISTER_MEMPOOL(gamemempool, RMIInitOfflineRegisterBackObjectImpl, 64, " RMIInitOfflineRegisterBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMISaveOfflineRegisterBackObjectImpl, 64, " RMISaveOfflineRegisterBackObjectImpl")

REGISTER_MEMPOOL(gamemempool, RMIInitSpaceRecordBackObjectImpl, 64, " RMIInitSpaceRecordBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMISaveSpaceRecordBackObjectImpl, 64, " RMISaveSpaceRecordBackObjectImpl")

REGISTER_MEMPOOL(gamemempool, RMIInitChallengeUserObjectImpl, 64, " RMIInitChallengeUserObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMISaveChallengeUserObjectImpl, 64, " RMISaveChallengeUserObjectImpl")

REGISTER_MEMPOOL(gamemempool, RMICreateGuildBackObjectImpl, 64, "RMICreateGuildBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIDismissGuildBackObjectImpl, 64, "RMIDismissGuildBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIInitGuildBackObjectImpl, 64, "RMIInitGuildBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMISaveGuildBackObjectImpl, 64, "RMISaveGuildBackObjectImpl")


REGISTER_MEMPOOL(gamemempool, RMISavePublicSaleBackObjectImpl, 64, "RMISavePublicSaleBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIInitPublicSaleBackObjectImpl, 64, "RMIInitPublicSaleBackObjectImpl")

REGISTER_MEMPOOL(gamemempool, RMIInitFishPoolObjectImpl, 64, " RMIInitFishPoolObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMISaveFishPoolObjectImpl, 64, " RMISaveFishPoolObjectImpl")

#include "global/challengefield/challengeuser.hpp"
REGISTER_MEMPOOL(gamemempool, ChallengeUser, 64, "ChallengeUser")

#include "forcekickuserdelay.hpp"
REGISTER_MEMPOOL(gamemempool, ForceKickUserDelay, 64, "ForceKickerUserDelay")

#include "global/fishpool/fishpool.hpp"
REGISTER_MEMPOOL(gamemempool, FishPool, 64, "FishPool")

#include "rmiclient/rmigroleclient.h"
REGISTER_MEMPOOL(gamemempool, RMIGCreateCrossRoleBackObjectImpl, 64, "RMIGCreateCrossRoleBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIGRoleSaveBackObjectImplCrossRole, 64, "RMIGRoleSaveBackObjectImplCrossRole")

#include "global/cross/crossactivity/crossrecord.hpp"
REGISTER_MEMPOOL(gamemempool, CrossRecord, 64, "CrossRecord")

REGISTER_MEMPOOL(gamemempool, RMIInitCrossRecordObjectImpl, 64, " RMIInitCrossRecordObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMISaveCrossRecordObjectImpl, 64, " RMISaveCrossRecordObjectImpl")

REGISTER_MEMPOOL(gamemempool, RMIInitGlobalRoleObjectImpl, 64, "RMIInitGlobalRoleObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMISaveGlobalRoleObjectImpl, 64, "RMISaveGlobalRoleObjectImpl")

REGISTER_MEMPOOL(gamemempool, RMIInitWorldStatus2BackObjectImpl, 64, " RMIInitWorldStatus2BackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMISaveWorldStatus2BackObjectImpl, 64, " RMISaveWorldStatus2BackObjectImpl")
