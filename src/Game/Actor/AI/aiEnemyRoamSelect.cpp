// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyRoamSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool EnemyRoamSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be14u, 0x1048be18u, 0x100f0f50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f0f40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f0f30u>>(type);
}

bool EnemyRoamSelect::init_(sead::Heap* heap) { return true; }

void EnemyRoamSelect::loadParams_() {
    getStaticParam(&mHideGrassHeight_s, "HideGrassHeight");
    getDynamicParam(&mCentralPos_d, "CentralPos");
    getStaticParam(&mNotReturnDist_s, "NotReturnDist");
}

bool EnemyRoamSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool EnemyRoamSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool EnemyRoamSelect::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x025e5d04, &EnemyRoamSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025e46f8, &EnemyRoamSelect::init_);
BOTW_EXPORT(0x025e55f4, &EnemyRoamSelect::loadParams_);

BOTW_EXPORT(0x025e5dc0, &EnemyRoamSelect::isFinished);
BOTW_EXPORT(0x025e5dfc, &EnemyRoamSelect::isFailed);
BOTW_EXPORT(0x025e5e38, &EnemyRoamSelect::isChangeable);

} // namespace uking::ai
