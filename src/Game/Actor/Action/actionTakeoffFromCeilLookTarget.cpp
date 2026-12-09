// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTakeoffFromCeilLookTarget.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool TakeoffFromCeilLookTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aba0u, 0x1048ab9cu, 0x100afcb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ab98u, 0x1048ab94u, 0x100afca0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100afc90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100afc80u>>(type);
}

BOTW_EXPORT(0x0241da54, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0241d100u>);
BOTW_EXPORT(0x0241e138, &TakeoffFromCeilLookTarget::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0241d9e8,
            &constructActionWithPad<TakeoffFromCeilLookTarget, 0x100afce4u, 0x0241d048u, 0x48u>);

} // namespace uking::action
