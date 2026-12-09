// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonBarrierOn.h"

namespace uking::action {

void GanonBarrierOn::loadParams_() { getStaticParam(&mASName_s, "ASName"); }

bool GanonBarrierOn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f4cu, 0x10488f50u, 0x1005e9ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005e9dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005e9ccu>>(type);
}

BOTW_EXPORT(0x0223ade8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0223b1e0, &GanonBarrierOn::loadParams_);
BOTW_EXPORT(0x0223b4dc, &GanonBarrierOn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
