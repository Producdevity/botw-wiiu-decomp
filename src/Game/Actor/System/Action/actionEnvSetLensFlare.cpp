// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/System/Action/actionEnvSetLensFlare.h"

namespace uking::action {

bool EnvSetLensFlare::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd3cu, 0x10493a04u, 0x102b80bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102b80acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102b809cu>>(type);
}

bool EnvSetLensFlare::init_(sead::Heap* heap) { return true; }

void EnvSetLensFlare::leave_() {}

void EnvSetLensFlare::loadParams_() { getDynamicParam(&mPresetIndex_d, "PresetIndex"); }

BOTW_EXPORT(0x0338e118, &EnvSetLensFlare::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0338e1d4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0338dd18, &EnvSetLensFlare::init_);
BOTW_EXPORT(0x0338dd38, &EnvSetLensFlare::leave_);
BOTW_EXPORT(0x0338dd3c, &EnvSetLensFlare::loadParams_);

} // namespace uking::action
