#include "Game/Actor/AI/aiEnemyEscapeMove.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct NavActorView {
    BOTW_PAD(0x0, 0x39c);
    gptr<void> mNavMeshChar;
};
BOTW_CHECK_OFFSET(NavActorView, mNavMeshChar, 0x39c);

} // namespace

bool EnemyEscapeMove::isChangeable() const { return forwardChildBool<0x34u>(this); }

void EnemyEscapeMove::loadParams_() {
    auto* actor = reinterpret_cast<NavActorView*>(rawPtr(mActor));
    if (rawPtr(actor->mNavMeshChar) == nullptr)
        return;
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mBehindCheckDist_s, "BehindCheckDist");
}

bool EnemyEscapeMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bca4u, 0x1048bca0u, 0x100ea214u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ea204u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ea1f4u>>(type);
}

BOTW_EXPORT(0x025a4fb0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025a5004, &EnemyEscapeMove::isChangeable);
BOTW_EXPORT(0x025a5040, &EnemyEscapeMove::loadParams_);
BOTW_EXPORT(0x025a744c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025a7488, &aiPostLeave);
BOTW_EXPORT(0x025a7494, &EnemyEscapeMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
