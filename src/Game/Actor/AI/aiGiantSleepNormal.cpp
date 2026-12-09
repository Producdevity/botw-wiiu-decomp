// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGiantSleepNormal.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GiantSleepNormal::loadParams_() {
    botw::abi::call<void>(0x028e85b4u, this); // base::loadParams_
    getStaticParam(&mForceAwakeDist_s, "ForceAwakeDist");
    getStaticParam(&mAwakeRbName_s, "AwakeRbName");
}

bool GiantSleepNormal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c220u, 0x1048c224u, 0x10101500u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c218u, 0x1048c21cu, 0x101014f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101014e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101014d0u>>(type);
}

BOTW_EXPORT(0x02657a70, &GiantSleepNormal::loadParams_);

BOTW_EXPORT(0x026572dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028e7f84u>);
BOTW_EXPORT(0x02657fd4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02658164, &GiantSleepNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
