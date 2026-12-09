// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyTargetInAreaSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void EnemyTargetInAreaSelect::loadParams_() {
    botw::abi::call<void>(0x02922440u, this); // base::loadParams_
    getStaticParam(&mLengthXZ_s, "LengthXZ");
    getStaticParam(&mLengthMaxY_s, "LengthMaxY");
    getStaticParam(&mLengthMinY_s, "LengthMinY");
    getStaticParam(&mCentOffset_s, "CentOffset");
}

bool EnemyTargetInAreaSelect::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x029220a0u, this, heap);
}

void EnemyTargetInAreaSelect::leave_() { botw::abi::call<void>(0x0292243cu, this); }

bool EnemyTargetInAreaSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be78u, 0x1048be74u, 0x100f32d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4e0u, 0x1048b4e4u, 0x100f32c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f32b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f32a8u>>(type);
}

BOTW_EXPORT(0x025f9430, &EnemyTargetInAreaSelect::loadParams_);

BOTW_EXPORT(0x025f93cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0292204cu>);
BOTW_EXPORT(0x025f9420, &EnemyTargetInAreaSelect::init_);
BOTW_EXPORT(0x025f942c, &EnemyTargetInAreaSelect::leave_);
BOTW_EXPORT(0x025f9870, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025f98bc, &EnemyTargetInAreaSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
