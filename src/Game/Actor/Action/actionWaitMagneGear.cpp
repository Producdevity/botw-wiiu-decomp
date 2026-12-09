// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitMagneGear.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WaitMagneGear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae3cu, 0x1048ae40u, 0x100b7d54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b7d44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b7d34u>>(type);
}

BOTW_EXPORT(0x0244a220, &constructAction<WaitMagneGear, 0x100b7d64u>);
BOTW_EXPORT(0x0244a284, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0244a390, &WaitMagneGear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
