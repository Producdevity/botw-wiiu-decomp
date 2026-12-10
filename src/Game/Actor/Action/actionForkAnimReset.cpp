// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAnimReset.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkAnimReset::loadParams_() {
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
}

bool ForkAnimReset::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488864u, 0x10488868u, 0x1004c8ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004c8bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004c8acu>>(type);
}

void ForkAnimReset::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mTargetBone_s), 0x0);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mSeqBank_s), 0x0);
    botw::abi::call<void>(0x0370d910u, val_2, val_1, val_3, 1u);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x021e96d4, &ForkAnimReset::enter_);
BOTW_EXPORT(0x021e9608, &constructAction<ForkAnimReset, 0x1004c8f8u>);
BOTW_EXPORT(0x021e9678, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e9730, &ForkAnimReset::loadParams_);
BOTW_EXPORT(0x021e9884, &ForkAnimReset::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
