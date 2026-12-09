// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSideStepLand.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSideStepLand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490008u, 0x104910a8u, 0x101d7d74u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d7d64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d7d54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d7d44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d7d34u>>(type);
}

BOTW_EXPORT(0x02cd258c, &PlayerSideStepLand::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cd26cc, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd1bf4,
            &constructActionWithPad<PlayerSideStepLand, 0x101d7dc0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
