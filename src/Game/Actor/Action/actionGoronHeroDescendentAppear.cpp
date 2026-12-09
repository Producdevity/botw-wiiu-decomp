// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGoronHeroDescendentAppear.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GoronHeroDescendentAppear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104891dcu, 0x104891e0u, 0x10066250u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10066240u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10066230u>>(type);
}

BOTW_EXPORT(0x02265cbc, &constructAction<GoronHeroDescendentAppear, 0x10066268u>);
BOTW_EXPORT(0x02265d20, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02265ed0, &GoronHeroDescendentAppear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
