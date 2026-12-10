// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStopEventMiniGameTime.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool StopEventMiniGameTime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a998u, 0x1048a99cu, 0x100aa210u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aa200u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aa1f0u>>(type);
}

bool StopEventMiniGameTime::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x1046d6c8u);
    detail::writeField<u32>(gval_1, 0x14, static_cast<u32>(2u));
    return true;
}

BOTW_EXPORT(0x023ffe64, &StopEventMiniGameTime::oneShot_);
BOTW_EXPORT(0x023ffdac, &constructAction<StopEventMiniGameTime, 0x100aa228u>);
BOTW_EXPORT(0x023ffe10, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023fff6c, &StopEventMiniGameTime::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
