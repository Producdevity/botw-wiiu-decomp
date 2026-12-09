// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTimeSpecControllerRumble.h"

namespace uking::action {

bool TimeSpecControllerRumble::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048acbcu, 0x1048acc0u, 0x100b2cf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b2ce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b2cd0u>>(type);
}

bool TimeSpecControllerRumble::init_(sead::Heap* heap) { return true; }

void TimeSpecControllerRumble::leave_() {}

void TimeSpecControllerRumble::loadParams_() {
    getStaticParam(&mPattern_s, "Pattern");
    getDynamicParam(&mSeconds_d, "Seconds");
    getDynamicParam(&mIsWait_d, "IsWait");
}

BOTW_EXPORT(0x0242c0e4, &TimeSpecControllerRumble::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0242b830, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0242b884, &TimeSpecControllerRumble::init_);
BOTW_EXPORT(0x0242b9d0, &TimeSpecControllerRumble::leave_);
BOTW_EXPORT(0x0242b9d4, &TimeSpecControllerRumble::loadParams_);

} // namespace uking::action
