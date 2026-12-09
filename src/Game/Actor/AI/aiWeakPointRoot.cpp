// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWeakPointRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void WeakPointRoot::loadParams_() {
    getStaticParam(&mOwnerDamage_s, "OwnerDamage");
    getStaticParam(&mIsBreakable_s, "IsBreakable");
    getStaticParam(&mIsSyncDamage_s, "IsSyncDamage");
    getStaticParam(&mIsShowCriticalEffect_s, "IsShowCriticalEffect");
    getStaticParam(&mIsNoReaction_s, "IsNoReaction");
}

bool WeakPointRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c2bcu, 0x1048c2c0u, 0x1017094cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1017093cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10170904u>>(type);
}

BOTW_EXPORT(0x0296edc0, &WeakPointRoot::loadParams_);

BOTW_EXPORT(0x0296f494, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0296f4e0, &WeakPointRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
