// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWaistRotEnemyArrowAttack.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void WaistRotEnemyArrowAttack::loadParams_() {
    botw::abi::call<void>(0x02590840u, this); // base::loadParams_
    getStaticParam(&mRandomPredictFrame_s, "RandomPredictFrame");
}

bool WaistRotEnemyArrowAttack::init_(sead::Heap* heap) { return true; }

void WaistRotEnemyArrowAttack::leave_() {}

bool WaistRotEnemyArrowAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e188u, 0x1048e18cu, 0x1016eda0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bc20u, 0x1048bc24u, 0x1016ed90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016ed80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016ed70u>>(type);
}

BOTW_EXPORT(0x02963910, &WaistRotEnemyArrowAttack::loadParams_);

BOTW_EXPORT(0x02963880, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029638d4, &WaistRotEnemyArrowAttack::init_);
BOTW_EXPORT(0x0296390c, &WaistRotEnemyArrowAttack::leave_);
BOTW_EXPORT(0x02963ff0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02964038, &WaistRotEnemyArrowAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
