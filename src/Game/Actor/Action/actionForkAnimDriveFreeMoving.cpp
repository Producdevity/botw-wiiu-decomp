// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAnimDriveFreeMoving.h"

namespace uking::action {

bool ForkAnimDriveFreeMoving::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048884cu, 0x10488850u, 0x1004c4d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004c4c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004c4b4u>>(type);
}

BOTW_EXPORT(0x021e846c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e8854, &ForkAnimDriveFreeMoving::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
