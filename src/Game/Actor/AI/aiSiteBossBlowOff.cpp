#include "Game/Actor/AI/aiSiteBossBlowOff.h"

namespace uking::ai {

bool SiteBossBlowOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dad0u, 0x1048dad4u, 0x10154ea8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10154e98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10154e88u>>(type);
}

BOTW_EXPORT(0x028abed0, (&constructAiZero<SiteBossBlowOff, kAiCtor, 0x10154f6cu>));
BOTW_EXPORT(0x028abf68, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028ac840, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028ac87c, &aiPostLeave);
BOTW_EXPORT(0x028ac888, &SiteBossBlowOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
