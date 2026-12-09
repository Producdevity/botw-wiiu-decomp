// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAnimDriveMove.h"

namespace uking::action {

void ForkAnimDriveMove::loadParams_() { getStaticParam(&mTargetBone_s, "TargetBone"); }

bool ForkAnimDriveMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488854u, 0x10488858u, 0x1004c61cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004c60cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004c5fcu>>(type);
}

BOTW_EXPORT(0x021e89ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e8ca0, &ForkAnimDriveMove::loadParams_);
BOTW_EXPORT(0x021e8dd0, &ForkAnimDriveMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
