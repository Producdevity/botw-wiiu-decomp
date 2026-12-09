#include "Game/Actor/AI/aiCastleLynelBattle.h"

namespace uking::ai {

bool CastleLynelBattle::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0273ca60u, this, heap);
}

void CastleLynelBattle::leave_() { botw::abi::call<void>(0x0273e078u, this); }

bool CastleLynelBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b744u, 0x1048b748u, 0x100d86f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b73cu, 0x1048b740u, 0x100d86e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d86d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d86c0u>>(type);
}

void CastleLynelBattle::loadParams_() { botw::abi::call<void>(0x0273e07cu, this); }

BOTW_EXPORT(0x02537b30, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0273c9e4u>);
BOTW_EXPORT(0x02537b84, &CastleLynelBattle::init_);
BOTW_EXPORT(0x02537b90, &CastleLynelBattle::leave_);
BOTW_EXPORT(0x02537d4c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02537d88, &aiPostLeave);
BOTW_EXPORT(0x02537d94, &CastleLynelBattle::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02537b94, &CastleLynelBattle::loadParams_);

} // namespace uking::ai
