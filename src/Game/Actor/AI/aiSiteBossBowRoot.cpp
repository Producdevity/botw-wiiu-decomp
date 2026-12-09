// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossBowRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SiteBossBowRoot::loadParams_() {
    botw::abi::call<void>(0x028c65a8u, this); // uking::ai::SiteBossRoot::loadParams_
    getStaticParam(&mArrowRainAttackPower_s, "ArrowRainAttackPower");
    getStaticParam(&mAtMinPower_s, "AtMinPower");
    getStaticParam(&mReflectArrowAttackPower_s, "ReflectArrowAttackPower");
    getStaticParam(&mDemoName_s, "DemoName");
}

bool SiteBossBowRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dae8u, 0x1048daecu, 0x101553d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048dae0u, 0x1048dae4u, 0x101553b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101553a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10155398u>>(type);
}

BOTW_EXPORT(0x028b1154, &SiteBossBowRoot::loadParams_);

BOTW_EXPORT(0x028b1470, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028b14c0, &SiteBossBowRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
