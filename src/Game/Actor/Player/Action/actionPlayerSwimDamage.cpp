// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSwimDamage.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSwimDamage::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490064u, 0x10491100u, 0x101da2e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101da2d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101da2c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101da2b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101da2a8u>>(type);
}

BOTW_EXPORT(0x02ce1a10, &PlayerSwimDamage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ce1b50, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ce1620, &constructActionWithPad<PlayerSwimDamage, 0x101da318u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
