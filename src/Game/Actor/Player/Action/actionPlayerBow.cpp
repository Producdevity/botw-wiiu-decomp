// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerBow.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerBow::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe64u, 0x10490ed8u, 0x101c90a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c9098u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c9088u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c9078u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c9068u>>(type);
}

BOTW_EXPORT(0x02c65c20, &PlayerBow::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c65d60, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c655c4, &constructActionWithPad<PlayerBow, 0x101c90dcu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
