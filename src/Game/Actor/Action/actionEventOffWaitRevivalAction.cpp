// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventOffWaitRevivalAction.h"

namespace uking::action {

bool EventOffWaitRevivalAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd88u, 0x10492c90u, 0x102a58f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a58e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a58d0u>>(type);
}

BOTW_EXPORT(0x032b57f0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b5f64, &EventOffWaitRevivalAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
