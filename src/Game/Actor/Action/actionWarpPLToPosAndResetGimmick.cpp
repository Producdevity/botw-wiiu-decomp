// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpPLToPosAndResetGimmick.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void WarpPLToPosAndResetGimmick::loadParams_() {
    getDynamicParam(&mRotationY_d, "RotationY");
    getDynamicParam(&mDestination_d, "Destination");
    getDynamicParam(&mSystemResetOption_d, "SystemResetOption");
    getDynamicParam(&mAdditionalResetActor_d, "AdditionalResetActor");
}

bool WarpPLToPosAndResetGimmick::init_(sead::Heap* heap) { return true; }

void WarpPLToPosAndResetGimmick::leave_() {}

bool WarpPLToPosAndResetGimmick::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aedcu, 0x1048aee0u, 0x100b9b28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b9b18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b9b08u>>(type);
}

void WarpPLToPosAndResetGimmick::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    auto* gval_3 = detail::readGlobalPtr(0x10463ee8u);
    u32 res_4 = botw::abi::call<u32>(0x02c581dcu, gval_3);
    if (res_4 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x02453b4c, &WarpPLToPosAndResetGimmick::calc_);
BOTW_EXPORT(0x02453bc8, &WarpPLToPosAndResetGimmick::loadParams_);

BOTW_EXPORT(0x024539a8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024539fc, &WarpPLToPosAndResetGimmick::init_);
BOTW_EXPORT(0x02453bc4, &WarpPLToPosAndResetGimmick::leave_);
BOTW_EXPORT(0x02454c50, &WarpPLToPosAndResetGimmick::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
