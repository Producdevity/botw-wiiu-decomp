#include "Game/Actor/AI/aiEnemyEscapeRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct NavActorView {
    BOTW_PAD(0x0, 0x39c);
    gptr<void> mNavMeshChar;
};
BOTW_CHECK_OFFSET(NavActorView, mNavMeshChar, 0x39c);

} // namespace

bool EnemyEscapeRoot::isChangeable() const { return forwardChildBool<0x34u>(this); }

void EnemyEscapeRoot::loadParams_() {
    auto* actor = reinterpret_cast<NavActorView*>(rawPtr(mActor));
    if (rawPtr(actor->mNavMeshChar) == nullptr)
        return;
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool EnemyEscapeRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bcacu, 0x1048bca8u, 0x100ea48cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ea47cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ea46cu>>(type);
}

BOTW_EXPORT(0x025a7668, (&constructAiZero<EnemyEscapeRoot, kAiCtor, 0x100ea574u>));
BOTW_EXPORT(0x025a76d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025a7728, &EnemyEscapeRoot::isChangeable);
BOTW_EXPORT(0x025a7764, &EnemyEscapeRoot::loadParams_);
BOTW_EXPORT(0x025a85bc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025a85f8, &aiPostLeave);
BOTW_EXPORT(0x025a8604, &EnemyEscapeRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
