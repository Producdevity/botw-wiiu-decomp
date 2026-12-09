// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDamage.h"

namespace uking::action {

bool PlayerDamage::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048feb0u, 0x10490f2cu, 0x101cb7b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cb7a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cb798u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cb788u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cb778u>>(type);
}

BOTW_EXPORT(0x02c780b4, &PlayerDamage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c781f4, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
