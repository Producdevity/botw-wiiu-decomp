// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyRecognizeTarget.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void EnemyRecognizeTarget::loadParams_() {
    botw::abi::call<void>(0x025e0b40u, this); // uking::ai::EnemyRecognizeTargetBase::loadParams_
    getStaticParam(&mSummonNum_s, "SummonNum");
    getStaticParam(&mSummonGrassHeight_s, "SummonGrassHeight");
    getStaticParam(&mSummonCheckDist_s, "SummonCheckDist");
    getMapUnitParam(&mEquipItem1_m, "EquipItem1");
    getMapUnitParam(&mEquipItem2_m, "EquipItem2");
}

bool EnemyRecognizeTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bdf8u, 0x1048bdf4u, 0x100f03d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bc88u, 0x1048bc8cu, 0x100f03c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f03b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f03a0u>>(type);
}

BOTW_EXPORT(0x025de178, &EnemyRecognizeTarget::loadParams_);

BOTW_EXPORT(0x025deddc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025dee60, &EnemyRecognizeTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025def5c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025df250u>);

} // namespace uking::ai
