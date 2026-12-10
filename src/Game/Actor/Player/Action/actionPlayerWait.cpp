// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWait.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerWait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900a4u, 0x10491148u, 0x101dc368u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dc358u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dc348u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dc338u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dc328u>>(type);
}

bool PlayerWait::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cf0c8c, &PlayerWait::isChangeable);
BOTW_EXPORT(0x02cf0af8, &PlayerWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf0c38, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cefb7c, &constructActionWithPad<PlayerWait, 0x101dc3f0u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
