// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRememberMesOneActorEnemyRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void RememberMesOneActorEnemyRoot::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mRememberKey_s, "RememberKey");
}

void RememberMesOneActorEnemyRoot::leave_() { botw::abi::call<void>(0x025e83d8u, this); }

bool RememberMesOneActorEnemyRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b508u, 0x1048b50cu, 0x1014a670u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x1014a630u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014a620u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014a610u>>(type);
}

BOTW_EXPORT(0x028711b0, &RememberMesOneActorEnemyRoot::loadParams_);

BOTW_EXPORT(0x028711ac, &RememberMesOneActorEnemyRoot::leave_);
BOTW_EXPORT(0x02871550, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02871704, &RememberMesOneActorEnemyRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
