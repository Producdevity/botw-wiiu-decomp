// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyFindShootable.h"

namespace uking::ai {

bool EnemyFindShootable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bcc8u, 0x1048bcccu, 0x100ead48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ead38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ead28u>>(type);
}

bool EnemyFindShootable::init_(sead::Heap* heap) { return true; }

void EnemyFindShootable::loadParams_() {
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getStaticParam(&mAttOffset_s, "AttOffset");
    getStaticParam(&mCanGrabHeavy_s, "CanGrabHeavy");
    getStaticParam(&mGrabCheckRadius_s, "GrabCheckRadius");
    getStaticParam(&mChaseItemDist_s, "ChaseItemDist");
    getStaticParam(&mChaseItemSpeed_s, "ChaseItemSpeed");
}

BOTW_EXPORT(0x025acc04, &EnemyFindShootable::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025accc0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025ab7b4, &EnemyFindShootable::init_);
BOTW_EXPORT(0x025ac498, &EnemyFindShootable::loadParams_);

} // namespace uking::ai
