// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGoronHeroDescendentJump.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GoronHeroDescendentJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104891e4u, 0x104891e8u, 0x10066398u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487d74u, 0x10487d70u, 0x10066388u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10066378u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10066368u>>(type);
}

BOTW_EXPORT(0x02265ffc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0214e3f8u>);
BOTW_EXPORT(0x02266b30, &GoronHeroDescendentJump::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02265f8c,
            &constructActionWithPad<GoronHeroDescendentJump, 0x100663f0u, 0x0214e2f4u, 0x3cu>);

} // namespace uking::action
