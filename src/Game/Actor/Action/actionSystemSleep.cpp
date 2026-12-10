// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSystemSleep.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SystemSleep::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ab44u, 0x1048ab48u, 0x100af180u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100af170u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100af160u>>(type);
}

void SystemSleep::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::tail_call<void>(0x0378a24cu, detail::ptrOf(mActor), 0u);
}

BOTW_EXPORT(0x0241ad34, &SystemSleep::enter_);
BOTW_EXPORT(0x0241ac74, &constructAction<SystemSleep, 0x100af198u>);
BOTW_EXPORT(0x0241acd8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0241ae2c, &SystemSleep::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
