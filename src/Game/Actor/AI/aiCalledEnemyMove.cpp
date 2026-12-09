// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiCalledEnemyMove.h"

namespace uking::ai {

void CalledEnemyMove::loadParams_() {
    getStaticParam(&mLostDist_s, "LostDist");
    getStaticParam(&mWaitDist_s, "WaitDist");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool CalledEnemyMove::init_(sead::Heap* heap) { return true; }

bool CalledEnemyMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b710u, 0x1048b70cu, 0x100d7814u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d7804u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d77f4u>>(type);
}

BOTW_EXPORT(0x02531fb4, &CalledEnemyMove::loadParams_);

BOTW_EXPORT(0x025314b8, &CalledEnemyMove::init_);
BOTW_EXPORT(0x025326dc, &CalledEnemyMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
