#include "Game/Actor/AI/aiAssassinBossLastAttack.h"

namespace uking::ai {

bool AssassinBossLastAttack::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x024f1a20u, this, heap);
}

void AssassinBossLastAttack::leave_() { botw::abi::call<void>(0x024f1e90u, this); }

bool AssassinBossLastAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b450u, 0x1048b454u, 0x100ce910u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b448u, 0x1048b44cu, 0x100ce900u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ce8f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ce8e0u>>(type);
}

void AssassinBossLastAttack::loadParams_() { botw::abi::call<void>(0x024f1e94u, this); }

BOTW_EXPORT(0x024f24b4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024f19ccu>);
BOTW_EXPORT(0x024f2508, &AssassinBossLastAttack::init_);
BOTW_EXPORT(0x024f29d8, &AssassinBossLastAttack::leave_);
BOTW_EXPORT(0x024f2e24, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024f2e60, &aiPostLeave);
BOTW_EXPORT(0x024f2e6c, &AssassinBossLastAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024f29dc, &AssassinBossLastAttack::loadParams_);

} // namespace uking::ai
