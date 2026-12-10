// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFixedOrConstraint.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool FixedOrConstraint::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048863cu, 0x10488640u, 0x10046a0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100469fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100469ecu>>(type);
}

void FixedOrConstraint::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x3a4);
    if (val_2 != 0) {
        return;
    }
    botw::abi::tail_call<void>(0x03489294u, val_1, 1u);
}

BOTW_EXPORT(0x021d3898, &FixedOrConstraint::enter_);
BOTW_EXPORT(0x021d37d8, &constructAction<FixedOrConstraint, 0x10046a24u>);
BOTW_EXPORT(0x021d383c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021d39a8, &FixedOrConstraint::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
