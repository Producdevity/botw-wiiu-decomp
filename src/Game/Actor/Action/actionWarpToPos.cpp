// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpToPos.h"

namespace uking::action {

void WarpToPos::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetRot_d, "TargetRot");
}

bool WarpToPos::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af0cu, 0x1048af10u, 0x100ba474u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ba464u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ba454u>>(type);
}

BOTW_EXPORT(0x02458d54, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02458eb8, &WarpToPos::loadParams_);
BOTW_EXPORT(0x024593d4, &WarpToPos::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
