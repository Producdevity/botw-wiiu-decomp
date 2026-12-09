// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiInvincibleNearTarget.h"

namespace uking::ai {

void InvincibleNearTarget::loadParams_() {
    botw::abi::call<void>(0x026d6fbcu, this); // uking::ai::InvincibleNearTargetBase::loadParams_
    getStaticParam(&mGuardEndTime_s, "GuardEndTime");
    getStaticParam(&mGuardStartAngle_s, "GuardStartAngle");
    getStaticParam(&mGuardEndAngle_s, "GuardEndAngle");
}

bool InvincibleNearTarget::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026d6688u, this, heap);
}

void InvincibleNearTarget::leave_() { botw::abi::call<void>(0x026d6fa8u, this); }

bool InvincibleNearTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c708u, 0x1048c70cu, 0x101143c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c700u, 0x1048c704u, 0x101143b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101143a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10114390u>>(type);
}

BOTW_EXPORT(0x026d5ddc, &InvincibleNearTarget::loadParams_);

BOTW_EXPORT(0x026d5b90, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026d6600u>);
BOTW_EXPORT(0x026d5be4, &InvincibleNearTarget::init_);
BOTW_EXPORT(0x026d5dd8, &InvincibleNearTarget::leave_);
BOTW_EXPORT(0x026d63fc, &InvincibleNearTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
