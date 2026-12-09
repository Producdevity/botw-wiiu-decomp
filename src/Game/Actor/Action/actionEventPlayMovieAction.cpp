// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPlayMovieAction.h"

namespace uking::action {

void EventPlayMovieAction::loadParams_() { getDynamicParam(&mFileName_d, "FileName"); }

bool EventPlayMovieAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd90u, 0x10492c98u, 0x102a5b8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a5b6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a5b5cu>>(type);
}

BOTW_EXPORT(0x032b6508, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032b65dc, &EventPlayMovieAction::loadParams_);
BOTW_EXPORT(0x032b699c, &EventPlayMovieAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
