// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpToStaticAnchor.h"

namespace uking::action {

void WarpToStaticAnchor::loadParams_() {
    getDynamicParam(&mAnchorName_d, "AnchorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

bool WarpToStaticAnchor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af1cu, 0x1048af20u, 0x100ba748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ba738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ba728u>>(type);
}

BOTW_EXPORT(0x02459d90, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0245a1f0, &WarpToStaticAnchor::loadParams_);
BOTW_EXPORT(0x0245a728, &WarpToStaticAnchor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
