// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpMyHorse.h"

namespace uking::action {

void WarpMyHorse::loadParams_() {
    getDynamicParam(&mPositionX_d, "PositionX");
    getDynamicParam(&mPositionY_d, "PositionY");
    getDynamicParam(&mPositionZ_d, "PositionZ");
    getDynamicParam(&mDirection_d, "Direction");
}

bool WarpMyHorse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae84u, 0x1048ae88u, 0x100b8930u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b8920u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b8910u>>(type);
}

BOTW_EXPORT(0x0244c3c0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0244c5cc, &WarpMyHorse::loadParams_);
BOTW_EXPORT(0x0244cd10, &WarpMyHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
