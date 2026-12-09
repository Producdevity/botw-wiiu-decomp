// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpToAnchor.h"

namespace uking::action {

void WarpToAnchor::loadParams_() {
    getDynamicParam(&mDirectionY_d, "DirectionY");
    getDynamicParam(&mDestinationY_d, "DestinationY");
    getDynamicParam(&mDestinationZ_d, "DestinationZ");
    getDynamicParam(&mDestinationX_d, "DestinationX");
}

bool WarpToAnchor::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aef4u, 0x1048aef8u, 0x100b9f84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b9f74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b9f64u>>(type);
}

BOTW_EXPORT(0x0245661c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02456790, &WarpToAnchor::loadParams_);
BOTW_EXPORT(0x02456f50, &WarpToAnchor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
