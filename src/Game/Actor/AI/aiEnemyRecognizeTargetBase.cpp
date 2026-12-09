// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyRecognizeTargetBase.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void EnemyRecognizeTargetBase::loadParams_() {
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mCryInterval_s, "CryInterval");
    getStaticParam(&mRandomCryInterval_s, "RandomCryInterval");
    getStaticParam(&mRandomCryIntervalMax_s, "RandomCryIntervalMax");
    getStaticParam(&mSpreadDist_s, "SpreadDist");
    getStaticParam(&mNoCryDist_s, "NoCryDist");
}

bool EnemyRecognizeTargetBase::init_(sead::Heap* heap) { return true; }

bool EnemyRecognizeTargetBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bc88u, 0x1048bc8cu, 0x100f05c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f05b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f05a8u>>(type);
}

bool EnemyRecognizeTargetBase::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x025e0b40, &EnemyRecognizeTargetBase::loadParams_);

BOTW_EXPORT(0x025df300, &EnemyRecognizeTargetBase::init_);
BOTW_EXPORT(0x025e11dc, &EnemyRecognizeTargetBase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025e1298, &EnemyRecognizeTargetBase::isChangeable);

} // namespace uking::ai
