// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSandwormRRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SandwormRRoot::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mSandOffset_s, "SandOffset");
    getStaticParam(&mWeakPointDamageRate_s, "WeakPointDamageRate");
    getStaticParam(&mWeakChimicalDamageRate_s, "WeakChimicalDamageRate");
}

bool SandwormRRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d890u, 0x1048d894u, 0x1014e4c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x1014e458u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014e448u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014e438u>>(type);
}

BOTW_EXPORT(0x0288b708, &SandwormRRoot::loadParams_);

BOTW_EXPORT(0x0288c3d8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0288c58c, &SandwormRRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
