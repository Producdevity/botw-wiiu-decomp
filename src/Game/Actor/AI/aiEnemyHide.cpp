#include "Game/Actor/AI/aiEnemyHide.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct NavActorView {
    BOTW_PAD(0x0, 0x39c);
    gptr<void> mNavMeshChar;
};
BOTW_CHECK_OFFSET(NavActorView, mNavMeshChar, 0x39c);

} // namespace

bool EnemyHide::isChangeable() const { return forwardChildBool<0x34u>(this); }

void EnemyHide::loadParams_() {
    auto* actor = reinterpret_cast<NavActorView*>(rawPtr(mActor));
    if (rawPtr(actor->mNavMeshChar) == nullptr)
        return;
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mTurnStartAng_s, "TurnStartAng");
    getStaticParam(&mRepathTime_s, "RepathTime");
}

bool EnemyHide::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd04u, 0x1048bd00u, 0x100ebb00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ebaf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ebae0u>>(type);
}

BOTW_EXPORT(0x025b3a88, &EnemyHide::isChangeable);
BOTW_EXPORT(0x025b3ac4, &EnemyHide::loadParams_);
BOTW_EXPORT(0x025b4e9c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025b4ed8, &aiPostLeave);
BOTW_EXPORT(0x025b4ee4, &EnemyHide::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
