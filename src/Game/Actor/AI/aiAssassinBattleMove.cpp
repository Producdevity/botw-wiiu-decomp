#include "Game/Actor/AI/aiAssassinBattleMove.h"

namespace uking::ai {

bool AssassinBattleMove::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025d7ca0u, this, heap);
}

void AssassinBattleMove::leave_() { botw::abi::call<void>(0x025daec8u, this); }

bool AssassinBattleMove::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool AssassinBattleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b3e8u, 0x1048b3ecu, 0x100cd068u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b3d8u, 0x1048b3dcu, 0x100cd058u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cd048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cd038u>>(type);
}

BOTW_EXPORT(0x024e88a0, &AssassinBattleMove::init_);
BOTW_EXPORT(0x024e8c74, &AssassinBattleMove::leave_);
BOTW_EXPORT(0x024e902c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024e9068, &aiPostLeave);
BOTW_EXPORT(0x024e9074, &AssassinBattleMove::isChangeable);
BOTW_EXPORT(0x024e90dc, &AssassinBattleMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
