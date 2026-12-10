// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPauseMenuPlayerWait.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PauseMenuPlayerWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a064u, 0x1048a068u, 0x1008d4e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008d4d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008d4c0u>>(type);
}

void PauseMenuPlayerWait::calc_() {
    botw::abi::tail_call<void>(0x03799990u, detail::ptrOf(mActor), detail::globalPtr(0x10549dd0u),
                               detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x02356224, &PauseMenuPlayerWait::calc_);
BOTW_EXPORT(0x02356034, &constructAction<PauseMenuPlayerWait, 0x1008d524u>);
BOTW_EXPORT(0x02356098, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02356320, &PauseMenuPlayerWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
