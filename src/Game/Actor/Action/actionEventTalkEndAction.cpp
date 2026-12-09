// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventTalkEndAction.h"

namespace uking::action {

bool EventTalkEndAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fda4u, 0x10492cb0u, 0x102a6694u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a6684u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a6674u>>(type);
}

BOTW_EXPORT(0x032ba718, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032ba964, &EventTalkEndAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
