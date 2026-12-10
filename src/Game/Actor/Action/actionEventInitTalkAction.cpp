// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventInitTalkAction.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool EventInitTalkAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd80u, 0x10492c88u, 0x102a5688u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a5678u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a5668u>>(type);
}

void EventInitTalkAction::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x030ea2ccu, this, params);
}

BOTW_EXPORT(0x032b5320, &EventInitTalkAction::enter_);
BOTW_EXPORT(0x032b52b4, &constructAction<EventInitTalkAction, 0x102a5698u>);
BOTW_EXPORT(0x032b53d0, &EventInitTalkAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032b548c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
