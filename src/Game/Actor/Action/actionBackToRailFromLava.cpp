// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackToRailFromLava.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BackToRailFromLava::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048783cu, 0x10487840u, 0x10020bd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10020bc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10020bb0u>>(type);
}

BOTW_EXPORT(0x020fefbc, &constructAction<BackToRailFromLava, 0x10020bf8u>);
BOTW_EXPORT(0x020ff020, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020ff398, &BackToRailFromLava::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
