// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBikeWarpEffectValueSetter.h"

namespace uking::action {

void BikeWarpEffectValueSetter::loadParams_() {
    getDynamicParam(&mChangeType_d, "ChangeType");
    getDynamicParam(&mSetFrame_d, "SetFrame");
}

bool BikeWarpEffectValueSetter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486d98u, 0x10486d9cu, 0x1000b2ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000b2dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000b2ccu>>(type);
}

BOTW_EXPORT(0x0206bd24, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0206bfa0, &BikeWarpEffectValueSetter::loadParams_);
BOTW_EXPORT(0x0206c6a8, &BikeWarpEffectValueSetter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
