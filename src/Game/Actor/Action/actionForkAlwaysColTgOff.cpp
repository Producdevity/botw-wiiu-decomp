// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysColTgOff.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkAlwaysColTgOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104887f4u, 0x104887f8u, 0x1004b298u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004b288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004b278u>>(type);
}

void ForkAlwaysColTgOff::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c1a924u, detail::ptrOf(mActor));
    mFlags.set(Flag_Changeable);
}

void ForkAlwaysColTgOff::leave_() {
    botw::abi::tail_call<void>(0x02c1a75cu, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x021e3fac, &ForkAlwaysColTgOff::enter_);
BOTW_EXPORT(0x021e3fec, &ForkAlwaysColTgOff::leave_);
BOTW_EXPORT(0x021e3eec, &constructAction<ForkAlwaysColTgOff, 0x1004b2b0u>);
BOTW_EXPORT(0x021e3f50, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e40d8, &ForkAlwaysColTgOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
