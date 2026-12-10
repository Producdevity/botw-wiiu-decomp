// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkKnockBackNoRot.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkKnockBackNoRot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488be0u, 0x10488be4u, 0x100552f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487528u, 0x1048752cu, 0x100552e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x100552d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100552c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100552b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100552a4u>>(type);
}

void ForkKnockBackNoRot::calc_() { botw::abi::tail_call<void>(0x022c53a0u, this); }
void ForkKnockBackNoRot::loadParams_() { botw::abi::tail_call<void>(0x022c4d7cu, this); }

void ForkKnockBackNoRot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022c539cu, this);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02210bc4, &ForkKnockBackNoRot::enter_);
BOTW_EXPORT(0x02210bfc, &ForkKnockBackNoRot::calc_);
BOTW_EXPORT(0x02210c04, &ForkKnockBackNoRot::loadParams_);
BOTW_EXPORT(0x02210cf0, &ForkKnockBackNoRot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02210afc,
            &constructActionWithPad<ForkKnockBackNoRot, 0x1005530cu, 0x022c5338u, 0x4cu>);

} // namespace uking::action
