// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseFallAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool HorseFallAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdc8u, 0x10492cd8u, 0x102a7bf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a7be8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a7bd8u>>(type);
}

BOTW_EXPORT(0x032c805c, &constructAction<HorseFallAction, 0x102a7c20u>);
BOTW_EXPORT(0x032c80c0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032c83b4, &HorseFallAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
