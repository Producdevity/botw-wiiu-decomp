// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSystemFadeOutSleep.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SystemFadeOutSleep::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ab3cu, 0x1048ab40u, 0x100aed24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aed14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aed04u>>(type);
}

void SystemFadeOutSleep::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::tail_call<void>(0x0379a848u, detail::ptrOf(mActor), 0u);
}

BOTW_EXPORT(0x024198ec, &SystemFadeOutSleep::enter_);
BOTW_EXPORT(0x0241982c, &constructAction<SystemFadeOutSleep, 0x100aed3cu>);
BOTW_EXPORT(0x02419890, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024199e4, &SystemFadeOutSleep::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
