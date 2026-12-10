// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventOffWaitRevivalAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool EventOffWaitRevivalAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd88u, 0x10492c90u, 0x102a58f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a58e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a58d0u>>(type);
}

void EventOffWaitRevivalAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
    detail::writeField<u8>(this, 0x11, static_cast<u8>(0u));
    detail::writeField<u16>(this, 0x12, static_cast<u16>(0u));
}

BOTW_EXPORT(0x032b5844, &EventOffWaitRevivalAction::enter_);
BOTW_EXPORT(0x032b57f0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b5f64, &EventOffWaitRevivalAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
