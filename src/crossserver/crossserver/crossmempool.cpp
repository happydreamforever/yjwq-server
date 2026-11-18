#include "common/memory/mempool.h"

#include "crossuser/crossuser.h"
REGISTER_MEMPOOL(gamemempool, CrossUser, 64, "CrossUser")

#include "rmibackobjdef.h"
REGISTER_MEMPOOL(gamemempool, RMIInitCrossStatusBackObjectImpl, 64, "RMIInitCrossStatusBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMISaveCrossStatusBackObjectImpl, 64, "RMISaveCrossStatusBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMIInitCrossPersonRankBackObjectImpl, 64, "RMIInitCrossPersonRankBackObjectImpl")
REGISTER_MEMPOOL(gamemempool, RMISaveCrossPersonRankBackObjectImpl, 64, "RMISaveCrossPersonRankBackObjectImpl")



