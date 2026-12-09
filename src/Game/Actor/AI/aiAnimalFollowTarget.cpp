// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAnimalFollowTarget.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AnimalFollowTarget::loadParams_() {
    botw::abi::call<void>(0x026b40f0u, this); // uking::ai::HorseFollow::loadParams_
    getStaticParam(&mUseLocalOffsetType_s, "UseLocalOffsetType");
}

bool AnimalFollowTarget::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026b37ccu, this, heap);
}

void AnimalFollowTarget::leave_() { botw::abi::call<void>(0x026b3da4u, this); }

bool AnimalFollowTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b2bcu, 0x1048b2c0u, 0x100c9fe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b2b4u, 0x1048b2b8u, 0x100c9fd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c9fc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c9fb0u>>(type);
}

BOTW_EXPORT(0x024d4a0c, &AnimalFollowTarget::loadParams_);

BOTW_EXPORT(0x024d49a8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026b3778u>);
BOTW_EXPORT(0x024d49fc, &AnimalFollowTarget::init_);
BOTW_EXPORT(0x024d4a08, &AnimalFollowTarget::leave_);
BOTW_EXPORT(0x024d4b38, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024d4b90, &AnimalFollowTarget::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024d493c, (&constructAiZero<AnimalFollowTarget, 0x026b3658u, 0x100ca00cu, 0x4u>));

} // namespace uking::ai
