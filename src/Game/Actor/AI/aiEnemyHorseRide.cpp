#include "Game/Actor/AI/aiEnemyHorseRide.h"

namespace uking::ai {

bool EnemyHorseRide::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x032dd818u, this, heap);
}

bool EnemyHorseRide::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd20u, 0x1048bd24u, 0x100ec088u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bd18u, 0x1048bd1cu, 0x100ec040u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ec030u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ec020u>>(type);
}

BOTW_EXPORT(0x025b6420, &EnemyHorseRide::init_);
BOTW_EXPORT(0x025b756c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025b75a8, &aiPostLeave);
BOTW_EXPORT(0x025b75b4, &EnemyHorseRide::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
