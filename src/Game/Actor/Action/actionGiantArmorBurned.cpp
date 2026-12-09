// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantArmorBurned.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GiantArmorBurned::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104890c0u, 0x104890c4u, 0x100635c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104890b8u, 0x104890bcu, 0x100635b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100635a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10063590u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10063580u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10063570u>>(type);
}

BOTW_EXPORT(0x022580f8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022579d0u>);
BOTW_EXPORT(0x022584d4, &GiantArmorBurned::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02258094, &constructActionWithPad<GiantArmorBurned, 0x10063624u, 0x022578e0u, 0x28u>);

} // namespace uking::action
