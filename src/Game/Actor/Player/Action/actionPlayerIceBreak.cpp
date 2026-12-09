// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerIceBreak.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerIceBreak::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff64u, 0x10491004u, 0x101d1a74u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d1a64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d1a54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d1a44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d1a34u>>(type);
}

BOTW_EXPORT(0x02ca0ce0, &PlayerIceBreak::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca0e20, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca07c4, &constructActionWithPad<PlayerIceBreak, 0x101d1aa8u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
