// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDoorPullOpen.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerDoorPullOpen::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fee4u, 0x10490f88u, 0x101cda08u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cd9f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cd9e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cd9d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cd9c8u>>(type);
}

BOTW_EXPORT(0x02c8702c, &PlayerDoorPullOpen::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c8716c, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c86c3c,
            &constructActionWithPad<PlayerDoorPullOpen, 0x101cda40u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
