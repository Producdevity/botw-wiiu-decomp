// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFreezedInIce.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool FreezedInIce::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ed4u, 0x10488ed8u, 0x1029ae78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029ae68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029ae58u>>(type);
}

BOTW_EXPORT(0x03269c7c, &constructAction<FreezedInIce, 0x1029aea4u>);
BOTW_EXPORT(0x03269fb8, &FreezedInIce::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0326a074, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
