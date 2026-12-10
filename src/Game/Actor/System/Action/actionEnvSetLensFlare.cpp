// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/System/Action/actionEnvSetLensFlare.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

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

void EnvSetLensFlare::calc_() {}

void EnvSetLensFlare::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* gval_1 = detail::readGlobalPtr(0x1046f428u);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mPresetIndex_d), 0x0);
    botw::abi::tail_call<void>(0x0340a000u, gval_1, val_2);
}

BOTW_EXPORT(0x0338dd20, &EnvSetLensFlare::enter_);
BOTW_EXPORT(0x0338e118, &EnvSetLensFlare::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0338e1d4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0338dd18, &EnvSetLensFlare::init_);
BOTW_EXPORT(0x0338dd38, &EnvSetLensFlare::leave_);
BOTW_EXPORT(0x0338dd3c, &EnvSetLensFlare::loadParams_);

BOTW_EXPORT(0x0338dcac, &constructAction<EnvSetLensFlare, 0x102b80d8u>);
BOTW_EXPORT(0x0338dd34, &EnvSetLensFlare::calc_);

} // namespace uking::action
