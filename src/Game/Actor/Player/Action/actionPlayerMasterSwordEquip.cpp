// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerMasterSwordEquip.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerMasterSwordEquip::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffb4u, 0x10491054u, 0x101d43dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d43ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d438cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d437cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d436cu>>(type);
}

BOTW_EXPORT(0x02cb182c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cb1ce0, &PlayerMasterSwordEquip::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02cb17c8,
            &constructActionWithPad<PlayerMasterSwordEquip, 0x101d4400u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
