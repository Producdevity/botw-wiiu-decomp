// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTimeredPreJumpAttack.h"

namespace uking::action {

bool TimeredPreJumpAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aca4u, 0x1048aca8u, 0x100b2ac0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a114u, 0x1048a118u, 0x100b2ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a100u, 0x1048a0fcu, 0x100b2aa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b2a90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b2a80u>>(type);
}

BOTW_EXPORT(0x0242b570, &TimeredPreJumpAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0242b6b0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023629f8u>);

} // namespace uking::action
