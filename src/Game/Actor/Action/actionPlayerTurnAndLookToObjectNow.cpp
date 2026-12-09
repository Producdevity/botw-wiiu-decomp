// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayerTurnAndLookToObjectNow.h"

namespace uking::action {

bool PlayerTurnAndLookToObjectNow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a0e0u, 0x1048a0dcu, 0x1008eff4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a0ccu, 0x1048a0d0u, 0x1008efe4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a0c4u, 0x1048a0c8u, 0x1008efd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104899a4u, 0x104899a8u, 0x1008efc4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x1008efb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1008ef3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008ef2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008ef1cu>>(type);
}

BOTW_EXPORT(0x0235eec4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0235e164u>);
BOTW_EXPORT(0x0235fbc0, &PlayerTurnAndLookToObjectNow::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
