// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBowArrowHold.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BowArrowHold::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a88u, 0x10487a8cu, 0x10027204u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879f8u, 0x104879fcu, 0x100271f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100271d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100271c4u>>(type);
}

BOTW_EXPORT(0x02121cac, &BowArrowHold::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021216a4, &constructActionWithPad<BowArrowHold, 0x10027254u, 0x03261350u, 0x7cu>);

} // namespace uking::action
