// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerEventStartWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PlayerEventStartWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff00u, 0x10490fa0u, 0x101ce6ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ce6bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ce6acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ce69cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ce68cu>>(type);
}

bool PlayerEventStartWait::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c8cc20, &PlayerEventStartWait::isChangeable);
BOTW_EXPORT(0x02c8ca8c, &PlayerEventStartWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c8cbcc, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
