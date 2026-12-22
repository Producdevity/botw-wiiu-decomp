// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventAutoSaveAction.h"

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventAutoSaveAction::oneShot_() {
    void* mgr = detail::readGlobalPtr(0x1046d618u);
    if (!mgr)
        return false;
    void* sub = detail::readPtr(mgr, 0xac8);
    if (!sub)
        return false;
    return detail::vcallAt<bool>(sub, 0x00, 0x0c, 1u, 0u);
}

bool EventAutoSaveAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd4cu, 0x10492c64u, 0x102a48f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a48e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a48d0u>>(type);
}

BOTW_EXPORT(0x032b127c, &constructAction<EventAutoSaveAction, 0x102a4900u>);
BOTW_EXPORT(0x032b12e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b1334, &EventAutoSaveAction::oneShot_);
BOTW_EXPORT(0x032b145c, &EventAutoSaveAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
