#include "common/memory/mempool.h"

#include "rmibackobjdef.h"
REGISTER_MEMPOOL(gamemempool, RMIGetProfBackObjectImpl, 64, "RMIGetProfBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIUserLoginBackObjectImpl, 64, "RMIUserLoginBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIUserLoginBackObjectImplCreate, 64, "RMIUserLoginBackObjectImplCreate")
REGISTER_MEMPOOL(gamemempool, RMIAddRoleBackObjectImpl, 64, "RMIAddRoleBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIRemoveRoleBackObjectImpl, 64, "RMIRemoveRoleBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIPassAntiWallowBackObjectImpl, 64, "RMIPassAntiWallowBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIAddNameInfoBackObjectImpl, 64, "RMIAddNameInfoBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIUpdateNameInfoBackObjectImpl, 64, "RMIUpdateNameInfoBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIDeleteNameInfoBackObjectImpl, 64, "RMIDeleteNameInfoBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIGetRoleInfoBackObjectImpl, 64, "RMIGetRoleInfoBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIGetRoleInfoBackObjectImplRoleReq, 64, "RMIGetRoleInfoBackObjectImplRoleReq")
REGISTER_MEMPOOL(gamemempool, RMICreateRoleBackObjectImpl, 64, "RMICreateRoleBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIDestroyRoleBackObjectImpl, 64, "RMIDestroyRoleBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIUserLoginBackObjectImplRole, 64, "RMIUserLoginBackObjectImplRole")
REGISTER_MEMPOOL(gamemempool, RMIForbidBackObjectImpl, 64, "RMIForbidBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMILoginGetCmdBackObjectImpl, 4, "RMILoginGetCmdBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMILoginInitWorldStatusBackObjectImpl, 4, "RMILoginInitWorldStatusBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMILoginSaveWorldStatusBackObjectImpl, 4, "RMILoginSaveWorldStatusBackObjectImpl")

#include "mergeloginmanager.h"
REGISTER_MEMPOOL(gamemempool, MergeLoginItem, 64, "MergeLoginItem")

OLD_USE_INTERNAL_NETWORK();
