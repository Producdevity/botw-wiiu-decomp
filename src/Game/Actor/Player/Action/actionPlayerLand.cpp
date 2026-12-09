// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLand.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerLand::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff98u, 0x10491038u, 0x101d2f10u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d2f00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d2ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d2ed0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d2ec0u>>(type);
}

BOTW_EXPORT(0x02ca8fcc, &PlayerLand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca910c, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca8364, &constructActionWithPad<PlayerLand, 0x101d2f70u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
