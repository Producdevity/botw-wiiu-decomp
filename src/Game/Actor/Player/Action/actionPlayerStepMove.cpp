// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerStepMove.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerStepMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049004cu, 0x104910e8u, 0x101d98ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d98dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d98ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d98bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d98acu>>(type);
}

bool PlayerStepMove::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cddc48, &PlayerStepMove::isChangeable);
BOTW_EXPORT(0x02cddab4, &PlayerStepMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cddbf4, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cdd014, &constructActionWithPad<PlayerStepMove, 0x101d9928u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
