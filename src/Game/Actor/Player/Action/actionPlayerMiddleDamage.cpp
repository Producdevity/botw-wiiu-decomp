// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerMiddleDamage.h"

namespace uking::action {

bool PlayerMiddleDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffb8u, 0x10491058u, 0x101d4548u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d4538u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d4528u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d4518u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d4508u>>(type);
}

BOTW_EXPORT(0x02cb2efc, &PlayerMiddleDamage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cb303c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
