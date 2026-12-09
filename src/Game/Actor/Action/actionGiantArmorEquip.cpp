// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantArmorEquip.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GiantArmorEquip::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104890d0u, 0x104890d4u, 0x10063944u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879f8u, 0x104879fcu, 0x10063934u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10063914u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10063904u>>(type);
}

BOTW_EXPORT(0x02258ff4, &GiantArmorEquip::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02258d28, &constructActionWithPad<GiantArmorEquip, 0x1006397cu, 0x03261350u, 0x78u>);

} // namespace uking::action
