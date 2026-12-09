// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpToScheduleAnchor.h"

namespace uking::action {

void WarpToScheduleAnchor::loadParams_() {
    getDynamicParam(&mAnchorName_d, "AnchorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

bool WarpToScheduleAnchor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af14u, 0x1048af18u, 0x100ba5c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ba5b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ba5a8u>>(type);
}

BOTW_EXPORT(0x02459554, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024596d8, &WarpToScheduleAnchor::loadParams_);
BOTW_EXPORT(0x02459c10, &WarpToScheduleAnchor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
