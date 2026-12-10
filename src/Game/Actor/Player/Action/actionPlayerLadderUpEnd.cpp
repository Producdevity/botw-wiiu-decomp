// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderUpEnd.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerLadderUpEnd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff90u, 0x10491030u, 0x101d2bc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d2bb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d2ba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d2b98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d2b88u>>(type);
}

bool PlayerLadderUpEnd::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02ca7974, &PlayerLadderUpEnd::isChangeable);
BOTW_EXPORT(0x02ca77e0, &PlayerLadderUpEnd::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca7920, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca7268, &constructActionWithPad<PlayerLadderUpEnd, 0x101d2c04u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
