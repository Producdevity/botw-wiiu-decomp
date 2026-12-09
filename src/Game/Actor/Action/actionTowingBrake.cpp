// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTowingBrake.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool TowingBrake::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad04u, 0x1048ad08u, 0x100b3520u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b3510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b3500u>>(type);
}

BOTW_EXPORT(0x0242e004, &constructAction<TowingBrake, 0x100b3564u>);
BOTW_EXPORT(0x0242e068, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0242e498, &TowingBrake::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
