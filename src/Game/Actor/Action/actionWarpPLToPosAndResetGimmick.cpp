// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpPLToPosAndResetGimmick.h"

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

BOTW_EXPORT(0x02453bc8, &WarpPLToPosAndResetGimmick::loadParams_);

BOTW_EXPORT(0x024539a8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024539fc, &WarpPLToPosAndResetGimmick::init_);
BOTW_EXPORT(0x02453bc4, &WarpPLToPosAndResetGimmick::leave_);
BOTW_EXPORT(0x02454c50, &WarpPLToPosAndResetGimmick::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
