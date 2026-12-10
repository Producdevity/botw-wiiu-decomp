// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderToClimb.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerLadderToClimb::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff8cu, 0x1049102cu, 0x101d2a40u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d2a30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d2a20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d2a10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d2a00u>>(type);
}

bool PlayerLadderToClimb::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02ca725c, &PlayerLadderToClimb::isChangeable);
BOTW_EXPORT(0x02ca70c8, &PlayerLadderToClimb::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca7208, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca6a78,
            &constructActionWithPad<PlayerLadderToClimb, 0x101d2a80u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
