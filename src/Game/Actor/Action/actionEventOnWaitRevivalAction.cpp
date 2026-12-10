// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventOnWaitRevivalAction.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventOnWaitRevivalAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd8cu, 0x10492c94u, 0x102a5a44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a5a34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a5a24u>>(type);
}

bool EventOnWaitRevivalAction::oneShot_() {
    botw::abi::call<void>(0x0379a9fcu, detail::ptrOf(mActor), 1u);
    return true;
}

BOTW_EXPORT(0x032b60d8, &EventOnWaitRevivalAction::oneShot_);
BOTW_EXPORT(0x032b6020, &constructAction<EventOnWaitRevivalAction, 0x102a5a5cu>);
BOTW_EXPORT(0x032b6084, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b61f4, &EventOnWaitRevivalAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
