// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLadderDownStart.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerLadderDownStart::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff7cu, 0x1049101cu, 0x101d2360u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d2350u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d2340u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d2330u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d2320u>>(type);
}

bool PlayerLadderDownStart::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02ca42cc, &PlayerLadderDownStart::isChangeable);
BOTW_EXPORT(0x02ca4138, &PlayerLadderDownStart::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02ca4278, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ca392c,
            &constructActionWithPad<PlayerLadderDownStart, 0x101d23a4u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
