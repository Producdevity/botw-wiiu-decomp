// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmDrivenHover.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AnmDrivenHover::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487548u, 0x1048754cu, 0x100193f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487540u, 0x10487544u, 0x100193e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100193d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100193c4u>>(type);
}

BOTW_EXPORT(0x020cf1e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020cf58cu>);
BOTW_EXPORT(0x020cf3c4, &AnmDrivenHover::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020cf174, &constructActionWithPad<AnmDrivenHover, 0x1001941cu, 0x020cf4c0u, 0x1cu>);

} // namespace uking::action
