#include "Game/Actor/AI/aiAssassinBossEscapeFromTarget.h"

namespace uking::ai {

bool AssassinBossEscapeFromTarget::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028a2e38u, this, heap);
}

void AssassinBossEscapeFromTarget::leave_() { botw::abi::call<void>(0x028a3408u, this); }

bool AssassinBossEscapeFromTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b41cu, 0x1048b418u, 0x100cda54u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b414u, 0x1048b410u, 0x100cda44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cda34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cda24u>>(type);
}

BOTW_EXPORT(0x024ec4c0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028a2de4u>);
BOTW_EXPORT(0x024ec514, &AssassinBossEscapeFromTarget::init_);
BOTW_EXPORT(0x024ec924, &AssassinBossEscapeFromTarget::leave_);
BOTW_EXPORT(0x024ed7cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024ed808, &aiPostLeave);
BOTW_EXPORT(0x024ed814, &AssassinBossEscapeFromTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
