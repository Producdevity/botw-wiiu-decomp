// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLifeChangeDemoCaller.h"

namespace uking::ai {

bool LifeChangeDemoCaller::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c99cu, 0x1048c9a0u, 0x1011eed0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011eec0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011eeb0u>>(type);
}

void LifeChangeDemoCaller::loadParams_() {
    getStaticParam(&mLifeRatio_s, "LifeRatio");
    getStaticParam(&mOnlyOnce_s, "OnlyOnce");
    getStaticParam(&mIsIgnorePlayerLand_s, "IsIgnorePlayerLand");
    getStaticParam(&mDemoName_s, "DemoName");
    getStaticParam(&mDemoEntryPoint_s, "DemoEntryPoint");
}

BOTW_EXPORT(0x0272d184, &LifeChangeDemoCaller::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0272c8dc, &LifeChangeDemoCaller::loadParams_);

} // namespace uking::ai
