// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDragonItemInCarryBox.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DragonItemInCarryBox::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487fb4u, 0x10487fb8u, 0x10034210u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487facu, 0x10487fb0u, 0x10034200u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100341f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100341e0u>>(type);
}

BOTW_EXPORT(0x0216aff0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022a7f10u>);
BOTW_EXPORT(0x0216b3fc, &DragonItemInCarryBox::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0216af84,
            &constructActionWithPad<DragonItemInCarryBox, 0x1003424cu, 0x022a7ea0u, 0x8u>);

} // namespace uking::action
