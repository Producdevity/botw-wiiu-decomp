// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpToDynamicPos.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void WarpToDynamicPos::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetFoward_d, "TargetFoward");
}

bool WarpToDynamicPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af00u, 0x1048aefcu, 0x100ba138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ba128u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ba118u>>(type);
}

BOTW_EXPORT(0x0245700c, &constructAction<WarpToDynamicPos, 0x100ba178u>);
BOTW_EXPORT(0x0245707c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0245728c, &WarpToDynamicPos::loadParams_);
BOTW_EXPORT(0x024577b8, &WarpToDynamicPos::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
