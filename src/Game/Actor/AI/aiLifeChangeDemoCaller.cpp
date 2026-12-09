// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLifeChangeDemoCaller.h"
#include "Game/Actor/AI/aiSkeleton.h"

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

bool LifeChangeDemoCaller::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool LifeChangeDemoCaller::isFailed() const { return forwardChildBool<0x24u>(this); }

bool LifeChangeDemoCaller::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x0272d184, &LifeChangeDemoCaller::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0272c8dc, &LifeChangeDemoCaller::loadParams_);

BOTW_EXPORT(0x0272d240, &LifeChangeDemoCaller::isFinished);
BOTW_EXPORT(0x0272d27c, &LifeChangeDemoCaller::isFailed);
BOTW_EXPORT(0x0272d2b8, &LifeChangeDemoCaller::isChangeable);

} // namespace uking::ai
